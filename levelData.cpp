#define INFO if (levelData.size() * 100 / total != last) \
	last = levelData.size() * 100 / total, cout << "[INFO] Processed: " << levelData.size() << "/" << total << "(" << last << "%)" << endl;

const int old_official_version = 1;
const int official_version = 3;
const int optimizer_version = 13;

class InitializationEntity: public LevelEntity {
	public:

	defineArchetypeName("Phigros Initialization");
};

class StageControllerEntity: public LevelEntity {
	public:

	defineArchetypeName("Phigros Stage Controller");
};

class InputManagerEntity: public LevelEntity {
	public:

	defineArchetypeName("Phigros Input Manager");
};

class FlickInputManagerEntity: public LevelEntity {
	public:
	
	defineArchetypeName("Phigros Flick Input Manager");
};

class JudgelineEntity: public LevelEntity {
	public:

	defineArchetypeName("Phigros Judgeline");
	defineLevelDataRef(speedEvent);
	defineLevelDataRef(moveXEvent);
	defineLevelDataRef(moveYEvent);
	defineLevelDataRef(rotateEvent);
	defineLevelDataRef(disappearEvent);
	defineLevelDataValue(bpm);
	defineLevelDataRef(father);
};

class SpeedEventEntity: public LevelEntity {
	public:

	defineArchetypeName("Phigros Judgeline Speed Event");
	defineLevelDataValue(startTime);
	defineLevelDataValue(endTime);
	defineLevelDataValue(start);
	defineLevelDataValue(end);
	defineLevelDataRef(next);
};

class CommonEventEntity: public LevelEntity {
	public:

	defineLevelDataValue(startTime);
	defineLevelDataValue(endTime);
	defineLevelDataValue(start);
	defineLevelDataValue(end);
	defineLevelDataValue(easing);
	defineLevelDataValue(easingLeft);
	defineLevelDataValue(easingRight);
	defineLevelDataValue(bezier);
	defineLevelDataValue(bezierP1);
	defineLevelDataValue(bezierP2);
	defineLevelDataValue(bezierP3);
	defineLevelDataValue(bezierP4);
	defineLevelDataRef(next);
};

class MoveXEventEntity: public CommonEventEntity {
	public:

	defineArchetypeName("Phigros Judgeline Move X Event");
};

class MoveYEventEntity: public CommonEventEntity {
	public:

	defineArchetypeName("Phigros Judgeline Move Y Event");
};

class RotateEventEntity: public CommonEventEntity {
	public:

	defineArchetypeName("Phigros Judgeline Rotate Event");
};

class DisappearEventEntity: public CommonEventEntity {
	public:

	defineArchetypeName("Phigros Judgeline Disappear Event");
};

class CommonNoteEntity: public LevelEntity {
	public:

	defineArchetypeName("Phigros Common Note");
	defineLevelDataValue(time);
	defineLevelDataValue(positionX);
	defineLevelDataValue(holdTime);
	defineLevelDataValue(speed);
	defineLevelDataValue(floorPosition);
	defineLevelDataValue(isAbove);
	defineLevelDataValue(isFake);
	defineLevelDataValue(isMulti);
	defineLevelDataRef(judgeline);
	defineLevelDataValue(bpm);
	defineLevelDataValue(size);
	defineLevelDataValue(yOffset);
	defineLevelDataValue(visibleTime);
	defineLevelDataValue(alpha);
	defineLevelDataValue(endFloorPosition); // Only be used in Hold Note; Decrypted
};

class NormalNoteEntity: public CommonNoteEntity {
	public:

	defineArchetypeName("Phigros Normal Note");
};

class FakeNormalNoteEntity: public NormalNoteEntity {
	public:

	defineArchetypeName("Phigros Fake Normal Note");
};

class DragNoteEntity: public CommonNoteEntity {
	public:

	defineArchetypeName("Phigros Drag Note");
};

class FakeDragNoteEntity: public DragNoteEntity {
	public:

	defineArchetypeName("Phigros Fake Drag Note");
};

class HoldNoteEntity: public CommonNoteEntity {
	public:

	defineArchetypeName("Phigros Hold Note");
};

class FakeHoldNoteEntity: public HoldNoteEntity {
	public:

	defineArchetypeName("Phigros Fake Hold Note");
};


class FlickNoteEntity: public CommonNoteEntity {
	public:

	defineArchetypeName("Phigros Flick Note");
};

class FakeFlickNoteEntity: public FlickNoteEntity {
	public:

	defineArchetypeName("Phigros Fake Flick Note");
};


class BpmChangeEntity: public LevelEntity {
	public:

	defineArchetypeName("#BPM_CHANGE");
    defineLevelDataValueDetailed(beat, "#BEAT");
    defineLevelDataValueDetailed(bpm, "#BPM");
};



// ========================================================================================
//
//               Official Phigros Format Chart --> Sonolus Level Data
//
// ========================================================================================



// 结构体定义
const double basicBpm = 120;
struct BPM {
	double startBeat, bpm;
	double basicTime;
};
struct PGRNote {
	int type, lineId;
	double time, endTime, offsetX;
	bool isAbove, isFake;
	double speed = 1, size = 1;
	double yOffset = 0, visibleTime = 999999, alpha = 1;
	double floorPosition = 0;

	Json::Value toJsonObject() {
		Json::Value obj;
		obj["type"] = type;
		obj["judgeline"] = lineId;
		obj["time"] = time;
		obj["holdTime"] = endTime - time;
		obj["positionX"] = offsetX;
		obj["isAbove"] = isAbove;
		obj["isFake"] = isFake;
		obj["speed"] = speed;
		obj["size"] = size;
		obj["yOffset"] = yOffset;
		obj["visibleTime"] = visibleTime;
		obj["alpha"] = alpha;
		obj["floorPosition"] = floorPosition;
		return obj;
	}
};
struct PGRSpeedEvent {
	double startTime, endTime;
	double start, end, floorPosition;

	Json::Value toJsonObject() {
		Json::Value obj;
		obj["startTime"] = startTime;
		obj["endTime"] = endTime;
		obj["start"] = start;
		obj["end"] = end;
		obj["floorPosition"] = floorPosition;
		return obj;
	}
};
struct PGREvent {
	double startTime, endTime;
	double start, end;
	int easing; 
	double easingLeft = 0, easingRight = 1;
	bool bezier = 0; 
	double bezierP1 = 0, bezierP2 = 0, bezierP3 = 0, bezierP4 = 0;

	Json::Value toJsonObject() {
		Json::Value obj;
		obj["startTime"] = startTime;
		obj["endTime"] = endTime;
		obj["start"] = start;
		obj["end"] = end;
		obj["easing"] = easing;
		obj["easingLeft"] = easingLeft;
		obj["easingRight"] = easingRight;
		obj["bezier"] = bezier;
		obj["bezierP1"] = bezierP1;
		obj["bezierP2"] = bezierP2;
		obj["bezierP3"] = bezierP3;
		obj["bezierP4"] = bezierP4;
		return obj;
	}
};
struct PGRJudgeline {
	double bpm;
	vector<PGRSpeedEvent> speedEvents;
	vector<PGREvent> moveXEvents, moveYEvents, rotateEvents, disappearEvents;
	vector<PGRNote> notesAbove, notesBelow;
	int father = -1;

	Json::Value toJsonObject() {
		Json::Value obj;
		obj["bpm"] = bpm;
		obj["numOfNotes"] = int(notesAbove.size()) + int(notesBelow.size());
		obj["numOfNotesAbove"] = int(notesAbove.size());
		obj["numOfNotesBelow"] = int(notesBelow.size());
		obj["speedEvents"].resize(0);
		for (int i = 0; i < speedEvents.size(); i++) obj["speedEvents"].append(speedEvents[i].toJsonObject());
		obj["judgeLineMoveXEvents"].resize(0);
		for (int i = 0; i < moveXEvents.size(); i++) obj["judgeLineMoveXEvents"].append(moveXEvents[i].toJsonObject());
		obj["judgeLineMoveYEvents"].resize(0);
		for (int i = 0; i < moveYEvents.size(); i++) obj["judgeLineMoveYEvents"].append(moveYEvents[i].toJsonObject());
		obj["judgeLineRotateEvents"].resize(0);
		for (int i = 0; i < rotateEvents.size(); i++) obj["judgeLineRotateEvents"].append(rotateEvents[i].toJsonObject());
		obj["judgeLineDisappearEvents"].resize(0);
		for (int i = 0; i < disappearEvents.size(); i++) obj["judgeLineDisappearEvents"].append(disappearEvents[i].toJsonObject());
		obj["notesAbove"].resize(0);
		for (int i = 0; i < notesAbove.size(); i++) obj["notesAbove"].append(notesAbove[i].toJsonObject());
		obj["notesBelow"].resize(0);
		for (int i = 0; i < notesBelow.size(); i++) obj["notesBelow"].append(notesBelow[i].toJsonObject());
		obj["father"] = father;
		return obj;
	}
};
string fromPGS(string json, double bgmOffset = 0) {
	Json::Value obj; json_decode(json, obj);
	int fmt = obj["formatVersion"].asInt();
	bgmOffset += obj["offset"].asDouble();
	Json::Value entities; int total = 0, current = 0; int last = 0;
	for (int i = 0; i < obj["judgeLineList"].size(); i++) { 
		auto item = obj["judgeLineList"][i];
		total++;
		total += item["speedEvents"].size();
		if (fmt == official_version || fmt == old_official_version) total += item["judgeLineMoveEvents"].size() * 2;
		else if (fmt == optimizer_version)
			total += item["judgeLineMoveXEvents"].size() + item["judgeLineMoveYEvents"].size();
		else cout << "Unknown format version: " << fmt << endl, exit(1);
		total += item["judgeLineRotateEvents"].size();
		total += item["judgeLineDisappearEvents"].size();
		total += item["notesAbove"].size();
		total += item["notesBelow"].size();
	}
	cout << "[INFO] Total Entities: " << total << endl;
	LevelRawData levelData;
	levelData.bgmOffset = bgmOffset;
	levelData.append(InitializationEntity());
	levelData.append(StageControllerEntity());
	levelData.append(InputManagerEntity());
	levelData.append(FlickInputManagerEntity());
	BpmChangeEntity bpmChange;
	bpmChange.beat = 0; bpmChange.bpm = 60;
	levelData.append(bpmChange);
	// 计算 MultiNote
	map<double, int> noteNumber;
	for (int i = 0; i < obj["judgeLineList"].size(); i++) {
		auto item = obj["judgeLineList"][i];
		double bpm = item["bpm"].asDouble();
		for (int j = 0; j < item["notesAbove"].size(); j++) {
			auto v = item["notesAbove"][j];
			double time = v["time"].asDouble() / bpm * 1.875;
			noteNumber[time]++;
		}
		for (int j = 0; j < item["notesBelow"].size(); j++) {
			auto v = item["notesBelow"][j];
			double time = v["time"].asDouble() / bpm * 1.875;
			noteNumber[time]++;
		}
	}
	// 标记判定线
	vector<JudgelineEntity> judgelineList;
	for (int i = 0; i < obj["judgeLineList"].size(); i++) { 
		auto item = obj["judgeLineList"][i];
		double bpm = item["bpm"].asDouble();
		JudgelineEntity judgeline;
		if (item.isMember("father") && item["father"].asInt() < judgelineList.size() && item["father"].asInt() >= 0)
			judgeline.father = judgelineList[item["father"].asInt()];

		// 添加 Speed Event
		vector<PGRSpeedEvent> speedEvents;
		LevelRawData speedData;
		int tmpSize = levelData.entities.size();
		for (int j = item["speedEvents"].size() - 1; j >= 0; j--) {
			auto v = item["speedEvents"][j];
			SpeedEventEntity speed;
			speed.startTime = v["startTime"].asDouble();
			speed.endTime = v["endTime"].asDouble();
			if (v.isMember("value")) speed.start = v["value"].asDouble(), speed.end = v["value"].asDouble();
			else speed.start = v["start"].asDouble(), speed.end = v["end"].asDouble();
			speed.next = j != item["speedEvents"].size() - 1 
				? speedData.back<SpeedEventEntity>() 
				: SpeedEventEntity();
			speedData.append(speed); INFO;
			// md
			// 官谱里面居然会出现 startTime < 0
			// 警钟长鸣
			if (v.isMember("value")) speedEvents.push_back({ max(0.0, v["startTime"].asDouble()), v["endTime"].asDouble(), v["value"].asDouble(), v["value"].asDouble(), 0 });
			else speedEvents.push_back({ max(0.0, v["startTime"].asDouble()), v["endTime"].asDouble(), v["start"].asDouble(), v["end"].asDouble(), 0 });
		}
		for (int j = speedData.entities.size() - 1; j >= 0; j--) levelData.entities.push_back(speedData.entities[j]);
		judgeline.speedEvent = item["speedEvents"].size()
			? levelData.get<SpeedEventEntity>(tmpSize) 
			: SpeedEventEntity();
		sort(speedEvents.begin(), speedEvents.end(), [&](PGRSpeedEvent a, PGRSpeedEvent b){ callStacks.push_back({}); return a.startTime + a.endTime < b.startTime + b.endTime; });
		// 哈哈
		// for 条件都是命名的 j 变量，结果语句用了 i 变量
		// 居然导致 LevelRawData 在函数结束释放时报 free(): invalid next size (fast)
		// 调了大半天才发现这个问题
		// 警钟长鸣
		for (int j = 1; j < speedEvents.size(); j++) speedEvents[j].floorPosition = speedEvents[j - 1].floorPosition + 
			(speedEvents[j - 1].endTime - speedEvents[j - 1].startTime) * (speedEvents[j - 1].end + speedEvents[j - 1].start) / 2 / bpm * 1.875;

		// 添加 Move Event
		if (fmt == official_version) {
			for (int j = item["judgeLineMoveEvents"].size() - 1; j >= 0; j--) {
				auto v = item["judgeLineMoveEvents"][j];
				
				MoveXEventEntity moveX;
				moveX.startTime = v["startTime"].asDouble();
				moveX.endTime = v["endTime"].asDouble();
				moveX.start = v["start"].asDouble();
				moveX.end = v["end"].asDouble();
				moveX.easing = v["easing"].asInt();
				moveX.easingLeft = v.isMember("easingLeft") ? v["easingLeft"].asInt() : 0;
				moveX.easingRight = v.isMember("easingRight") ? v["easingRight"].asInt() : 1;
				moveX.bezier = v.isMember("bezier") ? v["bezier"].asInt() : 0;
				moveX.bezierP1 = v.isMember("bezierP1") ? v["bezierP1"].asDouble() : 0;
				moveX.bezierP2 = v.isMember("bezierP2") ? v["bezierP2"].asDouble() : 0;
				moveX.bezierP3 = v.isMember("bezierP3") ? v["bezierP3"].asDouble() : 0;
				moveX.bezierP4 = v.isMember("bezierP4") ? v["bezierP4"].asDouble() : 0;
				moveX.next = j != item["judgeLineMoveEvents"].size() - 1
					? levelData.get<MoveXEventEntity>(levelData.size() - 2)
					: MoveXEventEntity();
				levelData.append(moveX); INFO;
				
				MoveYEventEntity moveY;
				moveY.startTime = v["startTime"].asDouble();
				moveY.endTime = v["endTime"].asDouble();
				moveY.start = v["start2"].asDouble();
				moveY.end = v["end2"].asDouble();
				moveY.easing = v["easing"].asInt();
				moveY.easingLeft = v.isMember("easingLeft") ? v["easingLeft"].asInt() : 0;
				moveY.easingRight = v.isMember("easingRight") ? v["easingRight"].asInt() : 1;
				moveY.bezier = v.isMember("bezier") ? v["bezier"].asInt() : 0;
				moveY.bezierP1 = v.isMember("bezierP1") ? v["bezierP1"].asDouble() : 0;
				moveY.bezierP2 = v.isMember("bezierP2") ? v["bezierP2"].asDouble() : 0;
				moveY.bezierP3 = v.isMember("bezierP3") ? v["bezierP3"].asDouble() : 0;
				moveY.bezierP4 = v.isMember("bezierP4") ? v["bezierP4"].asDouble() : 0;
				moveY.next = j != item["judgeLineMoveEvents"].size() - 1
					? levelData.get<MoveYEventEntity>(levelData.size() - 2)
					: MoveYEventEntity();
				levelData.append(moveY); INFO;
			} 
			judgeline.moveXEvent = item["judgeLineMoveEvents"].size()
					? levelData.get<MoveXEventEntity>(levelData.size() - 2) 
					: MoveXEventEntity();
			judgeline.moveYEvent = item["judgeLineMoveEvents"].size()
					? levelData.get<MoveYEventEntity>(levelData.size() - 1)
					: MoveYEventEntity();
		} else if (fmt == optimizer_version) {
			for (int j = item["judgeLineMoveXEvents"].size() - 1; j >= 0; j--) {
				auto v = item["judgeLineMoveXEvents"][j];
				MoveXEventEntity moveX;
				moveX.startTime = v["startTime"].asDouble();
				moveX.endTime = v["endTime"].asDouble();
				moveX.start = v["start"].asDouble();
				moveX.end = v["end"].asDouble();
				moveX.easing = v["easing"].asInt();
				moveX.easingLeft = v.isMember("easingLeft") ? v["easingLeft"].asInt() : 0;
				moveX.easingRight = v.isMember("easingRight") ? v["easingRight"].asInt() : 1;
				moveX.bezier = v.isMember("bezier") ? v["bezier"].asInt() : 0;
				moveX.bezierP1 = v.isMember("bezierP1") ? v["bezierP1"].asDouble() : 0;
				moveX.bezierP2 = v.isMember("bezierP2") ? v["bezierP2"].asDouble() : 0;
				moveX.bezierP3 = v.isMember("bezierP3") ? v["bezierP3"].asDouble() : 0;
				moveX.bezierP4 = v.isMember("bezierP4") ? v["bezierP4"].asDouble() : 0;
				moveX.next = j != item["judgeLineMoveXEvents"].size() - 1
					? levelData.get<MoveXEventEntity>(levelData.size() - 1)
					: MoveXEventEntity();
				levelData.append(moveX); INFO;
			} 
			judgeline.moveXEvent = item["judgeLineMoveXEvents"].size()
				? levelData.back<MoveXEventEntity>() 
				: MoveXEventEntity();
			
			for (int j = item["judgeLineMoveYEvents"].size() - 1; j >= 0; j--) {
				auto v = item["judgeLineMoveYEvents"][j];
				MoveYEventEntity moveY;
				moveY.startTime = v["startTime"].asDouble();
				moveY.endTime = v["endTime"].asDouble();
				moveY.start = v["start"].asDouble();
				moveY.end = v["end"].asDouble();
				moveY.easing = v["easing"].asInt();
				moveY.easingLeft = v.isMember("easingLeft") ? v["easingLeft"].asInt() : 0;
				moveY.easingRight = v.isMember("easingRight") ? v["easingRight"].asInt() : 1;
				moveY.bezier = v.isMember("bezier") ? v["bezier"].asInt() : 0;
				moveY.bezierP1 = v.isMember("bezierP1") ? v["bezierP1"].asDouble() : 0;
				moveY.bezierP2 = v.isMember("bezierP2") ? v["bezierP2"].asDouble() : 0;
				moveY.bezierP3 = v.isMember("bezierP3") ? v["bezierP3"].asDouble() : 0;
				moveY.bezierP4 = v.isMember("bezierP4") ? v["bezierP4"].asDouble() : 0;
				moveY.next = j != item["judgeLineMoveYEvents"].size() - 1
					? levelData.get<MoveYEventEntity>(levelData.size() - 1)
					: MoveYEventEntity();
				levelData.append(moveY); INFO;
			} 
			judgeline.moveYEvent = item["judgeLineMoveYEvents"].size()
				? levelData.back<MoveYEventEntity>() 
				: MoveYEventEntity();
		} else if (fmt == old_official_version) {
			for (int j = item["judgeLineMoveEvents"].size() - 1; j >= 0; j--) {
				auto v = item["judgeLineMoveEvents"][j];
				
				MoveXEventEntity moveX;
				moveX.startTime = v["startTime"].asDouble();
				moveX.endTime = v["endTime"].asDouble();
				moveX.start = (v["start"].asInt() / 1000) / 880.0;
				moveX.end = (v["end"].asInt() / 1000) / 880.0;
				moveX.easing = v["easing"].asInt();
				moveX.easingLeft = v.isMember("easingLeft") ? v["easingLeft"].asInt() : 0;
				moveX.easingRight = v.isMember("easingRight") ? v["easingRight"].asInt() : 1;
				moveX.bezier = v.isMember("bezier") ? v["bezier"].asInt() : 0;
				moveX.bezierP1 = v.isMember("bezierP1") ? v["bezierP1"].asDouble() : 0;
				moveX.bezierP2 = v.isMember("bezierP2") ? v["bezierP2"].asDouble() : 0;
				moveX.bezierP3 = v.isMember("bezierP3") ? v["bezierP3"].asDouble() : 0;
				moveX.bezierP4 = v.isMember("bezierP4") ? v["bezierP4"].asDouble() : 0;
				moveX.next = j != item["judgeLineMoveEvents"].size() - 1
					? levelData.get<MoveXEventEntity>(levelData.size() - 2)
					: MoveXEventEntity();
				levelData.append(moveX); INFO;
				
				MoveYEventEntity moveY;
				moveY.startTime = v["startTime"].asDouble();
				moveY.endTime = v["endTime"].asDouble();
				moveY.start = (v["start"].asInt() % 1000) / 520.0;
				moveY.end = (v["end"].asInt() % 1000) / 520.0;
				moveY.easing = v["easing"].asInt();
				moveY.easingLeft = v.isMember("easingLeft") ? v["easingLeft"].asInt() : 0;
				moveY.easingRight = v.isMember("easingRight") ? v["easingRight"].asInt() : 1;
				moveY.bezier = v.isMember("bezier") ? v["bezier"].asInt() : 0;
				moveY.bezierP1 = v.isMember("bezierP1") ? v["bezierP1"].asDouble() : 0;
				moveY.bezierP2 = v.isMember("bezierP2") ? v["bezierP2"].asDouble() : 0;
				moveY.bezierP3 = v.isMember("bezierP3") ? v["bezierP3"].asDouble() : 0;
				moveY.bezierP4 = v.isMember("bezierP4") ? v["bezierP4"].asDouble() : 0;
				moveY.next = j != item["judgeLineMoveEvents"].size() - 1
					? levelData.get<MoveYEventEntity>(levelData.size() - 2)
					: MoveYEventEntity();
				levelData.append(moveY); INFO;
			} 
			judgeline.moveXEvent = item["judgeLineMoveEvents"].size()
					? levelData.get<MoveXEventEntity>(levelData.size() - 2) 
					: MoveXEventEntity();
			judgeline.moveYEvent = item["judgeLineMoveEvents"].size()
					? levelData.get<MoveYEventEntity>(levelData.size() - 1)
					: MoveYEventEntity();
		}

		// 添加 Rotate Event
		for (int j = item["judgeLineRotateEvents"].size() - 1; j >= 0; j--) {
			auto v = item["judgeLineRotateEvents"][j];
			RotateEventEntity rotate;
			rotate.startTime = v["startTime"].asDouble();
			rotate.endTime = v["endTime"].asDouble();
			rotate.start = v["start"].asDouble();
			rotate.end = v["end"].asDouble();
			rotate.easing = v["easing"].asInt();
			rotate.easingLeft = v.isMember("easingLeft") ? v["easingLeft"].asInt() : 0;
			rotate.easingRight = v.isMember("easingRight") ? v["easingRight"].asInt() : 1;
			rotate.bezier = v.isMember("bezier") ? v["bezier"].asInt() : 0;
			rotate.bezierP1 = v.isMember("bezierP1") ? v["bezierP1"].asDouble() : 0;
			rotate.bezierP2 = v.isMember("bezierP2") ? v["bezierP2"].asDouble() : 0;
			rotate.bezierP3 = v.isMember("bezierP3") ? v["bezierP3"].asDouble() : 0;
			rotate.bezierP4 = v.isMember("bezierP4") ? v["bezierP4"].asDouble() : 0;
			rotate.next = j != item["judgeLineRotateEvents"].size() - 1
				? levelData.get<RotateEventEntity>(levelData.size() - 1)
				: RotateEventEntity();
			levelData.append(rotate); INFO;
		}
		judgeline.rotateEvent = item["judgeLineRotateEvents"].size()
			? levelData.back<RotateEventEntity>(
