#pragma once
#include <string>
#include <vector>

// 랭킹 한 줄
struct rankEntry
{
	std::string name;	// 이니셜 세 글자 (A~Z)
	int score;
	int level;			// 난이도 0 EASY, 1 NORMAL, 2 HARD
	int tank;			// 시작 탱크 0 CANNON, 1 MISSILE, 2 MULTI
	bool clear;			// 보스를 잡고 승리했는지
};

// records.json 에 저장되는 TOP 10 랭킹 (점수가 같으면 먼저 세운 기록이 위)
class ranking
{
public:
	static const int MAX_ENTRY = 10;
	static const char* const FILE_NAME;

	void load();
	bool save() const;

	int placeOf(int score) const;		// 이 점수가 들어갈 순위 (0부터). 못 들면 -1
	int insert(const rankEntry& entry);	// 넣은 순위, 못 들면 -1
	void rename(int index, const std::string& name);

	const std::vector<rankEntry>& getEntries() const { return _entries; }
	const std::string& getLastName() const { return _lastName; }
	void setLastName(const std::string& name) { _lastName = name; }

	static const char* levelName(int level);
	static const char* tankName(int tank);

private:
	std::vector<rankEntry> _entries;
	bool _locked = false;			// 파일이 있는데 못 읽었으면 덮어쓰지 않는다
	std::string _lastName = "AAA";	// 지난번에 입력한 이니셜 (다음 입력의 기본값)
};
