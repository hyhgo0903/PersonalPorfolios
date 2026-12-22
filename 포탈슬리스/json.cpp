#include "stdafx.h"
#include "json.h"
#include <cstdlib>

namespace
{
	const jsonValue NULL_VALUE;
}

size_t jsonValue::size() const
{
	if (_type == JARRAY) return _array.size();
	if (_type == JOBJECT) return _object.size();
	return 0;
}

const jsonValue& jsonValue::operator[](size_t index) const
{
	return (_type == JARRAY && index < _array.size()) ? _array[index] : NULL_VALUE;
}

const jsonValue& jsonValue::operator[](const char* key) const
{
	if (_type != JOBJECT) return NULL_VALUE;
	for (const auto& member : _object)
		if (member.first == key) return member.second;
	return NULL_VALUE;
}

jsonValue& jsonValue::set(const char* key, const jsonValue& value)
{
	for (auto& member : _object)
	{
		if (member.first == key)
		{
			member.second = value;
			return *this;
		}
	}
	_object.emplace_back(key, value);
	return *this;
}

jsonValue& jsonValue::push(const jsonValue& value)
{
	_array.push_back(value);
	return *this;
}

// ------------------------------------------------------------------ 쓰기

namespace
{
	void writeString(std::string& out, const std::string& s)
	{
		out += '"';
		for (char c : s)
		{
			switch (c)
			{
			case '"':  out += "\\\""; break;
			case '\\': out += "\\\\"; break;
			case '\n': out += "\\n";  break;
			case '\r': out += "\\r";  break;
			case '\t': out += "\\t";  break;
			default:
				if ((unsigned char)c < 0x20)
				{
					char buf[8];
					sprintf_s(buf, "\\u%04x", (unsigned char)c);
					out += buf;
				}
				else out += c;
			}
		}
		out += '"';
	}
}

bool jsonValue::hasOnlyScalars() const
{
	for (const auto& v : _array) if (!v.isScalar()) return false;
	for (const auto& m : _object) if (!m.second.isScalar()) return false;
	return true;
}

// 값이 스칼라뿐인 배열/객체는 한 줄로, 아니면 원소마다 줄을 바꿔 들여쓴다
void jsonValue::dumpTo(std::string& out, int indent) const
{
	switch (_type)
	{
	case JNULL:   out += "null"; return;
	case JBOOL:   out += _bool ? "true" : "false"; return;
	case JNUMBER:
	{
		char buf[32];
		if (_number == (double)(long long)_number) sprintf_s(buf, "%lld", (long long)_number);
		else sprintf_s(buf, "%.17g", _number);
		out += buf;
		return;
	}
	case JSTRING: writeString(out, _string); return;
	default: break;
	}

	const bool isArray = (_type == JARRAY);
	const size_t count = size();
	out += isArray ? '[' : '{';
	if (count == 0)
	{
		out += isArray ? ']' : '}';
		return;
	}

	const bool oneLine = hasOnlyScalars();
	const std::string pad(indent + 2, ' ');
	for (size_t i = 0; i < count; ++i)
	{
		if (oneLine) out += (i == 0) ? " " : ", ";
		else
		{
			if (i > 0) out += ',';
			out += '\n';
			out += pad;
		}
		if (isArray) _array[i].dumpTo(out, indent + 2);
		else
		{
			writeString(out, _object[i].first);
			out += ": ";
			_object[i].second.dumpTo(out, indent + 2);
		}
	}
	if (oneLine) out += ' ';
	else
	{
		out += '\n';
		out += std::string(indent, ' ');
	}
	out += isArray ? ']' : '}';
}

std::string jsonValue::dump() const
{
	std::string out;
	dumpTo(out, 0);
	out += '\n';
	return out;
}

// ------------------------------------------------------------------ 읽기

class jsonParser
{
public:
	explicit jsonParser(const std::string& text) : _s(text), _pos(0) {}

	bool parseDocument(jsonValue& out)
	{
		if (!parseValue(out, 0)) return false;
		skipSpace();
		return _pos == _s.size(); // 뒤에 쓰레기가 붙어 있으면 실패
	}

private:
	const std::string& _s;
	size_t _pos;

	static const int MAX_DEPTH = 64;

	void skipSpace()
	{
		while (_pos < _s.size() && (_s[_pos] == ' ' || _s[_pos] == '\t' || _s[_pos] == '\n' || _s[_pos] == '\r')) ++_pos;
	}

	bool match(const char* word)
	{
		size_t len = strlen(word);
		if (_s.compare(_pos, len, word) != 0) return false;
		_pos += len;
		return true;
	}

	bool parseValue(jsonValue& out, int depth)
	{
		if (depth > MAX_DEPTH) return false;
		skipSpace();
		if (_pos >= _s.size()) return false;

		char c = _s[_pos];
		if (c == '{') return parseObject(out, depth);
		if (c == '[') return parseArray(out, depth);
		if (c == '"')
		{
			std::string str;
			if (!parseString(str)) return false;
			out = jsonValue(str);
			return true;
		}
		if (match("true"))  { out = jsonValue(true);  return true; }
		if (match("false")) { out = jsonValue(false); return true; }
		if (match("null"))  { out = jsonValue();      return true; }
		return parseNumber(out);
	}

	bool parseNumber(jsonValue& out)
	{
		const char* begin = _s.c_str() + _pos;
		char* end = nullptr;
		double n = strtod(begin, &end);
		if (end == begin) return false;
		_pos += end - begin;
		out = jsonValue(n);
		return true;
	}

	static void appendUtf8(std::string& out, unsigned int cp)
	{
		if (cp < 0x80) out += (char)cp;
		else if (cp < 0x800) { out += (char)(0xC0 | (cp >> 6)); out += (char)(0x80 | (cp & 0x3F)); }
		else { out += (char)(0xE0 | (cp >> 12)); out += (char)(0x80 | ((cp >> 6) & 0x3F)); out += (char)(0x80 | (cp & 0x3F)); }
	}

	bool parseString(std::string& out)
	{
		++_pos; // 여는 따옴표
		while (_pos < _s.size())
		{
			char c = _s[_pos++];
			if (c == '"') return true;
			if (c != '\\') { out += c; continue; }
			if (_pos >= _s.size()) return false;
			char e = _s[_pos++];
			switch (e)
			{
			case '"': case '\\': case '/': out += e; break;
			case 'b': out += '\b'; break;
			case 'f': out += '\f'; break;
			case 'n': out += '\n'; break;
			case 'r': out += '\r'; break;
			case 't': out += '\t'; break;
			case 'u':
			{
				if (_pos + 4 > _s.size()) return false;
				char* end = nullptr;
				std::string hex = _s.substr(_pos, 4);
				unsigned long cp = strtoul(hex.c_str(), &end, 16);
				if (end != hex.c_str() + 4) return false;
				_pos += 4;
				appendUtf8(out, (unsigned int)cp);
				break;
			}
			default: return false;
			}
		}
		return false; // 닫는 따옴표가 없다
	}

	bool parseArray(jsonValue& out, int depth)
	{
		++_pos; // [
		out = jsonValue::array();
		skipSpace();
		if (_pos < _s.size() && _s[_pos] == ']') { ++_pos; return true; }
		while (true)
		{
			jsonValue item;
			if (!parseValue(item, depth + 1)) return false;
			out._array.push_back(item);
			skipSpace();
			if (_pos >= _s.size()) return false;
			if (_s[_pos] == ',') { ++_pos; continue; }
			if (_s[_pos] == ']') { ++_pos; return true; }
			return false;
		}
	}

	bool parseObject(jsonValue& out, int depth)
	{
		++_pos; // {
		out = jsonValue::object();
		skipSpace();
		if (_pos < _s.size() && _s[_pos] == '}') { ++_pos; return true; }
		while (true)
		{
			skipSpace();
			if (_pos >= _s.size() || _s[_pos] != '"') return false;
			std::string key;
			if (!parseString(key)) return false;
			skipSpace();
			if (_pos >= _s.size() || _s[_pos] != ':') return false;
			++_pos;
			jsonValue value;
			if (!parseValue(value, depth + 1)) return false;
			out.set(key.c_str(), value);
			skipSpace();
			if (_pos >= _s.size()) return false;
			if (_s[_pos] == ',') { ++_pos; continue; }
			if (_s[_pos] == '}') { ++_pos; return true; }
			return false;
		}
	}
};

bool jsonValue::parse(const std::string& text, jsonValue& out)
{
	jsonParser parser(text);
	jsonValue result;
	if (!parser.parseDocument(result)) return false;
	out = result;
	return true;
}
