#include "stdafx.h"
#include "ranking.h"
#include "json.h"
#include <fstream>
#include <sstream>

const char* const ranking::FILE_NAME = "records.json";

namespace
{
	const char* const LEVEL_NAMES[] = { "EASY", "NORMAL", "HARD" };
	const char* const TANK_NAMES[] = { "CANNON", "MISSILE", "MULTI" };
	const int FILE_VERSION = 1;

	// 이름으로 저장한 값을 다시 번호로 (모르는 이름이면 0)
	template <size_t N>
	int indexOf(const char* const (&names)[N], const std::string& name)
	{
		for (size_t i = 0; i < N; ++i) if (name == names[i]) return (int)i;
		return 0;
	}

	// 대문자 세 글자로 맞춘다 (모자라면 '-'로 채움)
	std::string normalizeName(const std::string& name)
	{
		std::string out;
		for (char c : name)
		{
			if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';
			if (c >= 'A' && c <= 'Z') out += c;
			if (out.size() == 3) break;
		}
		while (out.size() < 3) out += '-';
		return out;
	}
}

const char* ranking::levelName(int level)
{
	return (level >= 0 && level < 3) ? LEVEL_NAMES[level] : LEVEL_NAMES[0];
}

const char* ranking::tankName(int tank)
{
	return (tank >= 0 && tank < 3) ? TANK_NAMES[tank] : TANK_NAMES[0];
}

void ranking::load()
{
	_entries.clear();
	_locked = false;

	if (GetFileAttributesA(FILE_NAME) == INVALID_FILE_ATTRIBUTES) return; // 아직 기록이 없음
	std::ifstream file(FILE_NAME, std::ios::binary);
	if (!file)
	{	// 있는데 못 연다 (다른 프로그램이 잡고 있는 등) -> 이번엔 저장하지 않아서 기존 기록을 지킨다
		_locked = true;
		return;
	}
	std::stringstream buffer;
	buffer << file.rdbuf();
	file.close();

	std::string text = buffer.str();
	if (text.compare(0, 3, "\xEF\xBB\xBF") == 0) text.erase(0, 3); // 메모장 등이 붙이는 UTF-8 BOM

	jsonValue root;
	const bool parsed = jsonValue::parse(text, root);
	if (!parsed || root.getType() != jsonValue::JOBJECT || root["ranking"].getType() != jsonValue::JARRAY)
	{
		// 망가졌거나 모양이 다른 파일은 덮어쓰기 전에 옆에 남겨둔다
		CopyFileA(FILE_NAME, "records.broken.json", FALSE);
		return;
	}

	if (root["lastName"].getType() == jsonValue::JSTRING) _lastName = normalizeName(root["lastName"].asString());

	const jsonValue& list = root["ranking"];
	for (size_t i = 0; i < list.size(); ++i)
	{
		const jsonValue& item = list[i];
		rankEntry e;
		e.name = normalizeName(item["name"].asString());
		e.score = item["score"].asInt();
		e.level = indexOf(LEVEL_NAMES, item["level"].asString());
		e.tank = indexOf(TANK_NAMES, item["tank"].asString());
		e.clear = item["clear"].asBool();
		if (e.score > 0) insert(e); // insert가 정렬과 10개 제한을 맡는다
	}
}

bool ranking::save() const
{
	if (_locked) return false;
	jsonValue list = jsonValue::array();
	for (const rankEntry& e : _entries)
	{
		jsonValue item = jsonValue::object();
		item.set("name", e.name);
		item.set("score", e.score);
		item.set("level", levelName(e.level));
		item.set("tank", tankName(e.tank));
		item.set("clear", e.clear);
		list.push(item);
	}
	jsonValue root = jsonValue::object();
	root.set("version", FILE_VERSION);
	root.set("lastName", _lastName);
	root.set("ranking", list);

	// 임시 파일에 다 쓴 다음 바꿔치기 -> 쓰다가 꺼져도 기존 기록은 남는다
	const std::string tempName = std::string(FILE_NAME) + ".tmp";
	{
		std::ofstream file(tempName, std::ios::binary | std::ios::trunc);
		if (!file) return false;
		file << root.dump();
		file.close(); // 실제로 디스크에 쓰는 건 여기 -> 실패하면 기존 파일을 건드리지 않는다
		if (file.fail()) return false;
	}
	return MoveFileExA(tempName.c_str(), FILE_NAME, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != FALSE;
}

int ranking::placeOf(int score) const
{
	if (score <= 0) return -1;
	int place = 0;
	while (place < (int)_entries.size() && _entries[place].score >= score) ++place; // 같은 점수면 기존 기록 아래
	return place < MAX_ENTRY ? place : -1;
}

int ranking::insert(const rankEntry& entry)
{
	int place = placeOf(entry.score);
	if (place < 0) return -1;
	_entries.insert(_entries.begin() + place, entry);
	if ((int)_entries.size() > MAX_ENTRY) _entries.resize(MAX_ENTRY);
	return place;
}

void ranking::rename(int index, const std::string& name)
{
	if (index < 0 || index >= (int)_entries.size()) return;
	_entries[index].name = normalizeName(name);
}
