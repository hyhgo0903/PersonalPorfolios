#pragma once
#include <string>
#include <vector>
#include <utility>

// 저장 파일용 작은 JSON 값 (null, bool, 숫자, 문자열, 배열, 객체)
// 읽을 때는 키가 없거나 타입이 달라도 터지지 않고 기본값을 돌려준다.
class jsonValue
{
public:
	enum type { JNULL, JBOOL, JNUMBER, JSTRING, JARRAY, JOBJECT };

	jsonValue() : _type(JNULL), _bool(false), _number(0) {}
	jsonValue(bool b) : _type(JBOOL), _bool(b), _number(0) {}
	jsonValue(int n) : _type(JNUMBER), _bool(false), _number(n) {}
	jsonValue(double n) : _type(JNUMBER), _bool(false), _number(n) {}
	jsonValue(const char* s) : _type(JSTRING), _bool(false), _number(0), _string(s) {}
	jsonValue(const std::string& s) : _type(JSTRING), _bool(false), _number(0), _string(s) {}

	static jsonValue array()  { jsonValue v; v._type = JARRAY;  return v; }
	static jsonValue object() { jsonValue v; v._type = JOBJECT; return v; }

	type getType() const { return _type; }

	// 읽기
	bool asBool(bool def = false) const		{ return _type == JBOOL ? _bool : def; }
	int asInt(int def = 0) const			{ return (_type == JNUMBER && _number >= -2147483648.0 && _number <= 2147483647.0) ? (int)_number : def; }
	std::string asString(const std::string& def = "") const { return _type == JSTRING ? _string : def; }
	size_t size() const;
	const jsonValue& operator[](size_t index) const;		// 배열 원소 (없으면 null)
	const jsonValue& operator[](int index) const { return index < 0 ? (*this)[size()] : (*this)[(size_t)index]; } // v[0]이 키(nullptr)로 해석되지 않게
	const jsonValue& operator[](const char* key) const;		// 객체 멤버 (없으면 null)

	// 쓰기
	jsonValue& set(const char* key, const jsonValue& value);	// 객체에 멤버 추가/교체
	jsonValue& push(const jsonValue& value);					// 배열 끝에 추가

	std::string dump() const;										// 사람이 읽기 좋은 들여쓰기 문자열
	static bool parse(const std::string& text, jsonValue& out);	// 실패하면 false

private:
	type _type;
	bool _bool;
	double _number;
	std::string _string;
	std::vector<jsonValue> _array;
	std::vector<std::pair<std::string, jsonValue>> _object; // 넣은 순서대로 저장된다

	bool isScalar() const { return _type != JARRAY && _type != JOBJECT; }
	bool hasOnlyScalars() const;
	void dumpTo(std::string& out, int indent) const;
	friend class jsonParser;
};
