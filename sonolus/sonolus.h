using namespace std;

#define Constructor
#define Destructor
#define Blocked
#define NonType
#define CppLoop

// 解释器部分内容
int ForBlockCount = 0;
string callFromFile = "";
int callFromLine = 0;
int callFromColumn = 0;
string callFromFunc = "";
string callFromFuncParam = "";
string archetypeName = "";
string callbackName = "";

struct CallStack {
    string file;
    int line, column;
    string func, param;
};
vector<CallStack> callStacks;
void printStack() {
    cerr << "Call Stack: " << endl;
    for (int i = int(callStacks.size()) - 2; i >= 0; i--)
        cerr << "#" << int(callStacks.size()) - 2 - i
             << " in " << (callStacks[i].func == "" ? "???" : callStacks[i].func)
             << " (" << callStacks[i].param
             << ") at " << callStacks[i].file
             << ":"
             << callStacks[i].line << ":" << callStacks[i].column << endl;
}

#if false
// 用宏定义定义一个虚假函数，让解释器识别到这个函数并自动加到 UserDefined 函数列表中
void SonolusAssert() {}
#endif
// SonolusAssert 宏定义一定要禁止解释器解析，不然解释器会识别到两个同名的宏定义然后出现错误
#define DISABLE_INTERPRETER
#ifndef COMPILE_RUNTIME
// 供 IDE 识别的 SonolusAssert 函数
#define SonolusAssert(expr, ...) (void)( \
    (!!(expr)) || \
    (__builtin_SonolusAssert("", "", 0, 0, "", #expr, __VA_ARGS__), 0) \
)
#else
// 供编译器识别的 SonolusAssert 函数
#define SonolusAssert(arg1, arg2, arg3, arg4, arg5, expr, ...) (void)( \
    (!!(expr)) || \
    (__builtin_SonolusAssert(arg1, arg2, arg3, arg4, arg5, #expr, __VA_ARGS__), 0) \
)
#endif
#undef DISABLE_INTERPRETER
Blocked void __builtin_SonolusAssert(
    string callFromFuncParam, string callFromFunc, int callFromLine, int callFromColumn, string callFromFile,
    string exprString, const char* format, ...
) {
    callStacks.push_back({callFromFile, callFromLine, callFromColumn, callFromFunc, callFromFuncParam});

    const int size = 128 * 1024;
    va_list args;
    va_start(args, format);
    char buf[size];
    memset(buf, '\0', sizeof buf);
    int n = vsnprintf(buf, size, format, args);
    va_end(args);

    cerr << "Build Failed!" << endl << endl;
    cerr << "Error: " << buf << endl;
    cerr << "Assertion `" << exprString << "` failed!" << endl << endl;
    printStack();
    callStacks.pop_back();
    abort();
}

// 库部分内容

/*** Start of inlined file: json.h ***/
#ifndef JSON_H
#define JSON_H

#include<jsoncpp/json/json.h>

string json_encode(Json::Value val) {
    Json::FastWriter writer;
    return writer.write(val);
}

string json_pretty_encode(Json::Value val) {
    Json::StyledWriter writer;
    return writer.write(val);
}

bool json_decode(string json, Json::Value& res) {
    Json::Reader reader;
    return reader.parse(json, res);
}

Json::Value json_decode(string json) {
    Json::Reader reader; Json::Value res;
    reader.parse(json, res);
    return res;
}

#endif
/*** End of inlined file: json.h ***/



/*** Start of inlined file: gzip.h ***/
#ifndef GZIP_H
#define GZIP_H
#include<zlib.h>

#define MOD_GZIP_ZLIB_WINDOWSIZE 15
#define MOD_GZIP_ZLIB_CFACTOR    9
#define MOD_GZIP_ZLIB_BSIZE      8096

string compress_gzip(string str, int compressionlevel = Z_BEST_COMPRESSION) {
    z_stream zs;
    memset(&zs, 0, sizeof(zs));
    if (deflateInit2(&zs,
        compressionlevel,
        Z_DEFLATED,
        MOD_GZIP_ZLIB_WINDOWSIZE + 16,
        MOD_GZIP_ZLIB_CFACTOR,
        Z_DEFAULT_STRATEGY) != Z_OK
    ) throw(runtime_error("deflateInit2 failed while compressing."));
    char* x = const_cast<char*>(str.c_str());
    zs.next_in = (Bytef*)x;
    zs.avail_in = str.size();
    int ret;
    char outbuffer[32768];
    string outstring;
    while(true) {
        zs.next_out = reinterpret_cast<Bytef*>(outbuffer);
        zs.avail_out = sizeof(outbuffer);
        ret = deflate(&zs, Z_FINISH);
        if (outstring.size() < zs.total_out) outstring.append(outbuffer, zs.total_out - outstring.size());
        if (ret != Z_OK) break;
    }
    deflateEnd(&zs);
    if (ret != Z_STREAM_END) {
        ostringstream oss;
        oss << "Exception during zlib compression: (" << ret << ") " << zs.msg;
        throw(runtime_error(oss.str()));
    }
    return outstring;
}

string compress_deflate(string str, int compressionlevel = Z_BEST_COMPRESSION) {
    z_stream zs;
    memset(&zs, 0, sizeof(zs));
    if (deflateInit(&zs, compressionlevel) != Z_OK)
        throw(runtime_error("deflateInit failed while compressing."));
    zs.next_in = (Bytef*)(str.c_str());
    zs.avail_in = str.size();
    int ret;
    char outbuffer[32768];
    string outstring;
    while(true) {
        zs.next_out = reinterpret_cast<Bytef*>(outbuffer);
        zs.avail_out = sizeof(outbuffer);
        ret = deflate(&zs, Z_FINISH);
        if (outstring.size() < zs.total_out)
            outstring.append(outbuffer, zs.total_out - outstring.size());
        if (ret != Z_OK) break;
    }
    deflateEnd(&zs);
    if (ret != Z_STREAM_END) {
        ostringstream oss;
        oss << "Exception during zlib compression: (" << ret << ") " << zs.msg;
        throw(runtime_error(oss.str()));
    }
	return outstring;
}

string decompress_deflate(string str) {
    z_stream zs;
    memset(&zs, 0, sizeof(zs));
    if (inflateInit(&zs) != Z_OK)
        throw(runtime_error("inflateInit failed while decompressing."));
    zs.next_in = (Bytef*)(str.c_str());
    zs.avail_in = str.size();
    int ret;
    char outbuffer[32768];
    string outstring;
    while(true) {
        zs.next_out = reinterpret_cast<Bytef*>(outbuffer);
        zs.avail_out = sizeof(outbuffer);
        ret = inflate(&zs, 0);
        if (outstring.size() < zs.total_out)
            outstring.append(outbuffer, zs.total_out - outstring.size());
        if (ret != Z_OK) break;
    }
    inflateEnd(&zs);
    if (ret != Z_STREAM_END) {
        ostringstream oss;
        oss << "Exception during zlib decompression: (" << ret << ") " << zs.msg;
        throw(runtime_error(oss.str()));
    }
    return outstring;
}

string decompress_gzip(string str) {
    z_stream zs;
    memset(&zs, 0, sizeof(zs));
    if (inflateInit2(&zs, MOD_GZIP_ZLIB_WINDOWSIZE + 16) != Z_OK)
        throw(runtime_error("inflateInit failed while decompressing."));
    char* x = const_cast<char*>(str.c_str());
    zs.next_in = (Bytef*)x;
    zs.avail_in = str.size();
    int ret;
    char outbuffer[100010];
    string outstring;
    while (true) {
        zs.next_out = reinterpret_cast<Bytef*>(outbuffer);
        zs.avail_out = sizeof(outbuffer);
        ret = inflate(&zs, 0);
        if (outstring.size() < zs.total_out)
            outstring.append(outbuffer, zs.total_out - outstring.size());
        if (ret != Z_OK) break;
    }
    inflateEnd(&zs);
    if (ret != Z_STREAM_END) {
        ostringstream oss;
        oss << "Exception during zlib decompression: (" << ret << ") " << zs.msg;
        throw(runtime_error(oss.str()));
    }
    return outstring;
}

#endif

/*** End of inlined file: gzip.h ***/

string dist = "./dist";
map<int, set<string> > readable, writable;
map<int, string> blockName;


/*** Start of inlined file: FuncNode.h ***/
#ifndef FuncNode_H
#define FuncNode_H

class DataNode {
    public:

    bool isValue = true;
    double value = 0;
    string name = "";
    vector<int> param = {};

	bool operator < (const DataNode& a) const {
        if (a.isValue != isValue) return isValue < a.isValue;
        if (a.isValue) return value < a.value;
        else if (param == a.param) return name < a.name;
        else return param < a.param;
    }

	bool operator == (const DataNode& a) const {
		if (a.isValue != isValue) return false;
		if (isValue) return value == a.value;
		else return name == a.name && param == a.param;
	}

	Json::Value toJsonObject() {
		Json::Value res;
		if (isValue) res["value"] = value;
		else {
			res["func"] = name;
			res["args"].resize(0);
			for (int i = 0; i < param.size(); i++) res["args"].append(param[i]);
		}
		return res;
	}
};

map<DataNode, int> hashMap;
vector<DataNode> dataContainer;

class FuncNode {
	private:
	int nodeId = 0;

	int allocate(DataNode tmp) {
		if (hashMap.find(tmp) != hashMap.end()) return hashMap[tmp];
		hashMap[tmp] = dataContainer.size(); dataContainer.push_back(tmp);
		return hashMap[tmp];
	}

	public:
	Constructor FuncNode() {
		DataNode tmp = {
			isValue: true,
			value: 0
		};
		nodeId = allocate(tmp);
	}
	Constructor FuncNode(double value) {
		DataNode tmp = {
			isValue: true,
			value: value
		};
		nodeId = allocate(tmp);
	}
	Constructor FuncNode(string func, vector<FuncNode> args) {
		vector<int> nodes;
		for (int i = 0; i < args.size(); i++) nodes.push_back(args[i].nodeId);
		DataNode tmp = {
			isValue: false,
			name: func,
			param: nodes
		};
		nodeId = allocate(tmp);
	}

	string toString(int tabLength = 0) {
		stringstream ss; string pre = "";
		for (int i = 0; i < tabLength; i++) pre += "  ";
		DataNode node = dataContainer[nodeId];
		if (node.isValue) return ss << pre << node.value, ss.str();
		bool allValue = true;
		for (int i = 0; i < node.param.size(); i++) allValue &= dataContainer[node.param[i]].isValue;
		if (allValue) {
			ss << pre << node.name << "(";
			for (int i = 0; i < node.param.size(); i++)
				ss << dataContainer[node.param[i]].value << (i != node.param.size() - 1 ? ", " : "");
			ss << ")";
		} else {
			ss << pre << node.name << "(" << endl;
			for (int i = 0; i < node.param.size(); i++) {
				FuncNode newNode = 0;
				newNode.nodeId = node.param[i];
				ss << newNode.toString(tabLength + 1) << (i != node.param.size() - 1 ? ", " : "") << endl;
			} ss << pre << ")";
		}
		return ss.str();
	}

	DataNode getNode() {
		return dataContainer[nodeId];
	}
	int getNodeId() {
		return nodeId;
	}

	#ifndef COMPILE_RUNTIME
	operator bool() {
		return false;
	}
	#endif
};

ostream& operator << (ostream& fout, FuncNode node) {
	return fout << node.toString();
}

stack<vector<FuncNode> > nodesContainer;
stack<int> blockCounter;
stack<bool> addBlockCounter;
void createNodeContainer(bool add = true) {
	nodesContainer.push({});
	if (add) blockCounter.push(1);
	else blockCounter.top() += 1;
	addBlockCounter.push(add);
}
void SonolusRun(FuncNode code) {
	SonolusAssert(nodesContainer.size(), "You shouldn't do anything outside Archetypes!");
	nodesContainer.top().push_back(code);
}
FuncNode mergeNodeContainer() {
	assert(nodesContainer.size());
	auto c = nodesContainer.top(); nodesContainer.pop();
	if (addBlockCounter.top()) blockCounter.pop();
	else blockCounter.top() -= 1;
	addBlockCounter.pop();
	// SonolusAssert(c.size(), "Your Sonolus will boom if I accept your empty function.");
	if (c.size() == 0) c.push_back(0);
	FuncNode res = FuncNode("Block", { FuncNode("Execute", c) });
	return res;
}

#endif
/*** End of inlined file: FuncNode.h ***/

#define Get __builtin_Get
#define Set __builtin_Set
#define Spawn __builtin_Spawn

/*** Start of inlined file: Functions.h ***/
#ifndef Functions_H
#define Functions_H

#define default default_value

FuncNode Abs(FuncNode value) {
	vector<FuncNode> args;
	args.push_back(value);
	FuncNode code = FuncNode("Abs", args);
	return code;
}

FuncNode Add(vector<FuncNode> value) {
	vector<FuncNode> args;
	if(value.size() < 1) {
		cout << "Error: The argument \"value\" in function \"Add\" expect as least 1 values, but only " << value.size() << " was provided." << endl;
		cout << "    Error occurred in " << callFromFunc << " in " << callFromFile << ":" << callFromLine << ":" << callFromColumn << endl;
	}
	for (int i = 0; i < value.size(); i++) {
		args.push_back(value[i]);
	}
	FuncNode code = FuncNode("Add", args);
	return code;
}

FuncNode And(vector<FuncNode> value) {
	vector<FuncNode> args;
	if(value.size() < 1) {
		cout << "Error: The argument \"value\" in function \"And\" expect as least 1 values, but only " << value.size() << " was provided." << endl;
		cout << "    Error occurred in " << callFromFunc << " in " << callFromFile << ":" << callFromLine << ":" << callFromColumn << endl;
	}
	for (int i = 0; i < value.size(); i++) {
		args.push_back(value[i]);
	}
	FuncNode code = FuncNode("And", args);
	return code;
}

FuncNode Arccos(FuncNode value) {
	vector<FuncNode> args;
	args.push_back(value);
	FuncNode code = FuncNode("Arccos", args);
	return code;
}

FuncNode Arcsin(FuncNode value) {
	vector<FuncNode> args;
	args.push_back(value);
	FuncNode code = FuncNode("Arcsin", args);
	return code;
}

FuncNode Arctan(FuncNode value) {
	vector<FuncNode> args;
	args.push_back(value);
	FuncNode code = FuncNode("Arctan", args);
	return code;
}

FuncNode Arctan2(FuncNode y, FuncNode x) {
	vector<FuncNode> args;
	args.push_back(y);
	args.push_back(x);
	FuncNode code = FuncNode("Arctan2", args);
	return code;
}

FuncNode BeatToBPM(FuncNode beat) {
	vector<FuncNode> args;
	args.push_back(beat);
	FuncNode code = FuncNode("BeatToBPM", args);
	return code;
}

FuncNode BeatToStartingBeat(FuncNode beat) {
	vector<FuncNode> args;
	args.push_back(beat);
	FuncNode code = FuncNode("BeatToStartingBeat", args);
	return code;
}

FuncNode BeatToStartingTime(FuncNode beat) {
	vector<FuncNode> args;
	args.push_back(beat);
	FuncNode code = FuncNode("BeatToStartingTime", args);
	return code;
}

FuncNode BeatToTime(FuncNode beat) {
	vector<FuncNode> args;
	args.push_back(beat);
	FuncNode code = FuncNode("BeatToTime", args);
	return code;
}

FuncNode Block(FuncNode body) {
	vector<FuncNode> args;
	args.push_back(body);
	FuncNode code = FuncNode("Block", args);
	return code;
}

FuncNode Break(FuncNode count, FuncNode value) {
	vector<FuncNode> args;
	args.push_back(count);
	args.push_back(value);
	FuncNode code = FuncNode("Break", args);
	SonolusRun(code);
	return code;
}

FuncNode Ceil(FuncNode value) {
	vector<FuncNode> args;
	args.push_back(value);
	FuncNode code = FuncNode("Ceil", args);
	return code;
}

FuncNode Clamp(FuncNode x, FuncNode a, FuncNode b) {
	vector<FuncNode> args;
	args.push_back(x);
	args.push_back(a);
	args.push_back(b);
	FuncNode code = FuncNode("Clamp", args);
	return code;
}

FuncNode Copy(FuncNode srcId, FuncNode srcIndex, FuncNode dstId, FuncNode dstIndex, FuncNode count) {
	vector<FuncNode> args;
	args.push_back(srcId);
	args.push_back(srcIndex);
	args.push_back(dstId);
	args.push_back(dstIndex);
	args.push_back(count);
	FuncNode code = FuncNode("Copy", args);
	SonolusRun(code);
	return code;
}

FuncNode Cos(FuncNode value) {
	vector<FuncNode> args;
	args.push_back(value);
	FuncNode code = FuncNode("Cos", args);
	return code;
}

FuncNode Cosh(FuncNode value) {
	vector<FuncNode> args;
	args.push_back(value);
	FuncNode code = FuncNode("Cosh", args);
	return code;
}

FuncNode DebugLog(FuncNode value) {
	vector<FuncNode> args;
	args.push_back(value);
	FuncNode code = FuncNode("DebugLog", args);
	SonolusRun(code);
	return code;
}

FuncNode DebugPause() {
	vector<FuncNode> args;
	FuncNode code = FuncNode("DebugPause", args);
	SonolusRun(code);
	return code;
}

FuncNode DecrementPost(FuncNode id, FuncNode index) {
	vector<FuncNode> args;
	args.push_back(id);
	args.push_back(index);
	FuncNode code = FuncNode("DecrementPost", args);
	SonolusRun(code);
	return code;
}

FuncNode DecrementPostPointed(FuncNode id, FuncNode index, FuncNode offset) {
	vector<FuncNode> args;
	args.push_back(id);
	args.push_back(index);
	args.push_back(offset);
	FuncNode code = FuncNode("DecrementPostPointed", args);
	SonolusRun(code);
	return code;
}

FuncNode DecrementPostShifted(FuncNode id, FuncNode x, FuncNode y, FuncNode s) {
	vector<FuncNode> args;
	args.push_back(id);
	args.push_back(x);
	args.push_back(y);
	args.push_back(s);
	FuncNode code = FuncNode("DecrementPostShifted", args);
	SonolusRun(code);
	return code;
}

FuncNode DecrementPre(FuncNode id, FuncNode index) {
	vector<FuncNode> args;
	args.push_back(id);
	args.push_back(index);
	FuncNode code = FuncNode("DecrementPre", args);
	SonolusRun(code);
	return code;
}

FuncNode DecrementPrePointed(FuncNode id, FuncNode index, FuncNode offset) {
	vector<FuncNode> args;
	args.push_back(id);
	args.push_back(index);
	args.push_back(offset);
	FuncNode code = FuncNode("DecrementPrePointed", args);
	SonolusRun(code);
	return code;
}

FuncNode DecrementPreShifted(FuncNode id, FuncNode x, FuncNode y, FuncNode s) {
	vector<FuncNode> args;
	args.push_back(id);
	args.push_back(x);
	args.push_back(y);
	args.push_back(s);
	FuncNode code = FuncNode("DecrementPreShifted", args);
	SonolusRun(code);
	return code;
}

FuncNode Degree(FuncNode value) {
	vector<FuncNode> args;
	args.push_back(value);
	FuncNode code = FuncNode("Degree", args);
	return code;
}

FuncNode DestroyParticleEffect(FuncNode particleId) {
	vector<FuncNode> args;
	args.push_back(particleId);
	FuncNode code = FuncNode("DestroyParticleEffect", args);
	SonolusRun(code);
	return code;
}

FuncNode Divide(vector<FuncNode> value) {
	vector<FuncNode> args;
	if(value.size() < 1) {
		cout << "Error: The argument \"value\" in function \"Divide\" expect as least 1 values, but only " << value.size() << " was provided." << endl;
		cout << "    Error occurred in " << callFromFunc << " in " << callFromFile << ":" << callFromLine << ":" << callFromColumn << endl;
	}
	for (int i = 0; i < value.size(); i++) {
		args.push_back(value[i]);
	}
	FuncNode code = FuncNode("Divide", args);
	return code;
}

FuncNode DoWhile(FuncNode body, FuncNode test) {
	vector<FuncNode> args;
	args.push_back(body);
	args.push_back(test);
	FuncNode code = FuncNode("DoWhile", args);
	return code;
}

struct Draw_Group_x_y{
	FuncNode x;
	FuncNode y;
};
FuncNode Draw(FuncNode id, Draw_Group_x_y x_y0, Draw_Group_x_y x_y1, Draw_Group_x_y x_y2, Draw_Group_x_y x_y3, FuncNode z, FuncNode a) {
	vector<FuncNode> args;
	args.push_back(id);
	args.push_back(x_y0.x);
	args.push_back(x_y0.y);
	args.push_back(x_y1.x);
	args.push_back(x_y1.y);
	args.push_back(x_y2.x);
	args.push_back(x_y2.y);
	args.push_back(x_y3.x);
	args.push_back(x_y3.y);
	args.push_back(z);
	args.push_back(a);
	FuncNode code = FuncNode("Draw", args);
	SonolusRun(code);
	return code;
}

struct DrawCurvedB_Group_x_y{
	FuncNode x;
	FuncNode y;
};
FuncNode DrawCurvedB(FuncNode id, DrawCurvedB_Group_x_y x_y0, DrawCurvedB_Group_x_y x_y1, DrawCurvedB_Group_x_y x_y2, DrawCurvedB_Group_x_y x_y3, FuncNode z, FuncNode a, FuncNode n, FuncNode p, FuncNode q) {
	vector<FuncNode> args;
	args.push_back(id);
	args.push_back(x_y0.x);
	args.push_back(x_y0.y);
	args.push_back(x_y1.x);
	args.push_back(x_y1.y);
	args.push_back(x_y2.x);
	args.push_back(x_y2.y);
	args.push_back(x_y3.x);
	args.push_back(x_y3.y);
	args.push_back(z);
	args.push_back(a);
	args.push_back(n);
	args.push_back(p);
	args.push_back(q);
	FuncNode code = FuncNode("DrawCurvedB", args);
	SonolusRun(code);
	return code;
}

struct DrawCurvedBT_Group_x_y{
	FuncNode x;
	FuncNode y;
};
struct DrawCurvedBT_Group_p_q{
	FuncNode p;
	FuncNode q;
};
FuncNode DrawCurvedBT(FuncNode id, DrawCurvedBT_Group_x_y x_y0, DrawCurvedBT_Group_x_y x_y1, DrawCurvedBT_Group_x_y x_y2, DrawCurvedBT_Group_x_y x_y3, FuncNode z, FuncNode a, FuncNode n, DrawCurvedBT_Group_p_q p_q0, DrawCurvedBT_Group_p_q p_q1) {
	vector<FuncNode> args;
	args.push_back(id);
	args.push_back(x_y0.x);
	args.push_back(x_y0.y);
	args.push_back(x_y1.x);
	args.push_back(x_y1.y);
	args.push_back(x_y2.x);
	args.push_back(x_y2.y);
	args.push_back(x_y3.x);
	args.push_back(x_y3.y);
	args.push_back(z);
	args.push_back(a);
	args.push_back(n);
	args.push_back(p_q0.p);
	args.push_back(p_q0.q);
	args.push_back(p_q1.p);
	args.push_back(p_q1.q);
	FuncNode code = FuncNode("DrawCurvedBT", args);
	SonolusRun(code);
	return code;
}

struct DrawCurvedL_Group_x_y{
	FuncNode x;
	FuncNode y;
};
FuncNode DrawCurvedL(FuncNode id, DrawCurvedL_Group_x_y x_y0, DrawCurvedL_Group_x_y x_y1, DrawCurvedL_Group_x_y x_y2, DrawCurvedL_Group_x_y x_y3, FuncNode z, FuncNode a, FuncNode n, FuncNode p, FuncNode q) {
	vector<FuncNode> args;
	args.push_back(id);
	args.push_back(x_y0.x);
	args.push_back(x_y0.y);
	args.push_back(x_y1.x);
	args.push_back(x_y1.y);
	args.push_back(x_y2.x);
	args.push_back(x_y2.y);
	args.push_back(x_y3.x);
	args.push_back(x_y3.y);
	args.push_back(z);
	args.push_back(a);
	args.push_back(n);
	args
