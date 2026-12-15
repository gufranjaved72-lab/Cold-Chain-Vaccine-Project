// ============================================================================
// COLD CHAIN - Vaccine Depot Management System (Quetta Divisional Vaccine Cold Store)
// FCP (C++) Lab Semester Project, Fall 2026
// Parallel arrays, new/delete[], pointers, recursion, 2D arrays, files. No struct/class/STL containers.
// Every rule value is a named constant in the block below.
// ============================================================================
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cmath>
#include <cctype>
using namespace std;

// ---------- sizes ----------
const int NUM_VAC = 5;            // vaccines
const int NUM_BHU = 5;            // Basic Health Units
const int NUM_NODES = 6;          // depot (0) + 5 BHUs
const int NUM_FRIDGE = 6;
const int NUM_READ = 12;          // readings per fridge per day
const int READ_STEP_HOURS = 2;    // hours between readings
const int MAX_BATCH = 100;
const int MAX_REQ_LINES = 50;
const int MAX_USERS = 30;
const int MAX_TRIPS = 5;
const int MAX_VIALS = 100000;
const int MAX_INT_DIGITS = 9;

// ---------- login rules ----------
const int SHIFT_STEP = 3;         // password encoding shift
const int MAX_FAILS = 3;          // failed attempts that lock an account
const int MAX_RUN_FAILS = 5;      // failed tries of any kind in one run
const int PASS_MIN = 8;
const int PASS_MAX = 14;
const string PASS_SPECIALS = "@#$%";
const int USER_MIN = 3;
const int USER_MAX = 12;
const int YEAR_MIN = 25;
const int YEAR_MAX = 30;
const int YYMM_LEN = 4;

// ---------- batch code rules ----------
const int CODE_LEN = 17;
const int HYPHEN_1 = 3;
const int HYPHEN_2 = 7;
const int HYPHEN_3 = 12;
const int HYPHEN_4 = 15;
const int SUPPLIER_LEN = 3;
const int ALPHABET = 26;
const int DECIMAL_BASE = 10;
const int MONTHS_IN_YEAR = 12;
const int MONTHS_PER_YEAR_BASE = 100;   // YYMM = YY x 100 + MM
const int YEAR_BASE = 2000;
const int DAY_MIN = 1;
const int DAY_MAX = 31;
const int HOLD_DAY = 13;                // batches received on this day are kept on hold
const int SERIAL_DIGITS = 4;
const int OPV_INDEX = 1;                // OPV is vaccine 02 (index 1)
const int NEAR_EXPIRY_MONTHS = 2;
const string VAC_NAME[NUM_VAC] = {"BCG", "OPV", "Pentavalent", "Measles", "Tetanus Toxoid (TT)"};
const string VAC_SHORT[NUM_VAC] = {"BCG", "OPV", "Penta", "Measles", "TT"};
const int VAC_DOSES[NUM_VAC] = {20, 20, 10, 10, 10};
const string MONTH_NAME[MONTHS_IN_YEAR] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

// ---------- temperature rules ----------
const double SENSOR_FAIL_READING = -99.0;
const double GLITCH_BELOW = 1.25;       // below this a reading is a sensor glitch
const int FAIL_LIMIT = 4;               // failed readings that make a fridge SENSOR-FAIL
const double SAFE_LOW = 2.0;
const double SAFE_HIGH = 8.0;
const double CRIT_HIGH = 12.0;
const int BAD_RUN_LIMIT = 3;            // readings in a row outside the safe range
const double EPS = 1e-9;
const int DEFAULT_PRECISION = 6;

// ---------- BHU, allocation, boxes, van ----------
const int POP_UNIT = 1000;
const int DAYS_WEIGHT = 2;
const int RESERVE_PERCENT = 10;
const int PERCENT = 100;
const int DEFER_DIVISOR = 5;            // below needed / 5 the request is deferred
const int NUM_BOX_SIZES = 3;
const int BOX_SIZE[NUM_BOX_SIZES] = {50, 30, 5};
const string BOX_NAME[NUM_BOX_SIZES] = {"Large", "Medium", "Small"};
const int NO_SOLUTION = 1000000;
const int VAN_CAPACITY = 90;            // vials per trip
const double VAN_KMPH_Z = 50.0;         // van speed
const double STOP_HOURS = 0.25;         // time spent at each stop
const double MAX_TRIP_HOURS = 8.0;

// ---------- audit and report ----------
const int UNDO_SIZE = 5;
const int LOG_SHOW = 15;
const string APP_BANNER = "ColdNet v2.3";
const string REPORT_SEAL = "Report sealed: QCS-7";

// ---------- file names ----------
const string USERS_FILE = "users.txt";
const string INVENTORY_FILE = "inventory.txt";
const string TEMP_FILE = "temp_log.txt";
const string BHUS_FILE = "bhus.txt";
const string REQUESTS_FILE = "requests.txt";
const string DIST_FILE = "distances.txt";
const string REJECTED_FILE = "rejected.txt";
const string AUDIT_FILE = "audit_log.txt";
const string ALLOC_PREFIX = "allocation_";
const string DISPATCH_PREFIX = "dispatch_";
const string REPORT_PREFIX = "report_";

// ---------- codes (named values for results) ----------
const int ERR_NONE = 0, ERR_FORMAT = 1, ERR_SUPPLIER = 2, ERR_VACCINE = 3, ERR_MONTH = 4, ERR_FRIDGE = 5, ERR_CHECK = 6;
const string ERR_NAME[7] = {"OK", "FORMAT", "SUPPLIER", "VACCINE", "MONTH", "FRIDGE", "CHECK"};
const int FR_OK = 0, FR_WARN = 1, FR_COMP = 2, FR_SENSOR = 3;
const string FR_NAME[4] = {"OK", "WARNING", "COMPROMISED", "SENSOR-FAIL"};
const int EXP_EXPIRED = 0, EXP_NEAR = 1, EXP_OK = 2;
const string EXP_NAME[3] = {"EXPIRED", "NEAR-EXPIRY", "OK"};
const int ST_USABLE = 0, ST_EXPIRED = 1, ST_COMP = 2, ST_SENSOR = 3, ST_EMPTY = 4, ST_HOLD = 5;
const string STATE_NAME[6] = {"USABLE", "EXPIRED", "COMPROMISED FRIDGE", "SENSOR-FAIL", "EMPTY", "ON HOLD"};
const int AL_NONE = 0, AL_FULL = 1, AL_STOCKOUT = 2, AL_DEFER = 3, AL_PARTIAL = 4;
const string AL_NAME[5] = {"-", "FULL", "STOCK-OUT", "DEFERRED", "PARTIAL"};
const int UNDO_ADD = 1, UNDO_EDIT = 2, UNDO_DELETE = 3;
const int LOGIN_OK = 0, LOGIN_UNKNOWN = 1, LOGIN_LOCKED = 2, LOGIN_WRONG = 3;
const int SEARCH_KINDS = 4;

// ---------- menu ----------
const int OPT_LOAD = 1, OPT_VIEW = 2, OPT_ADD = 3, OPT_EDIT = 4, OPT_DELETE = 5, OPT_UNDO = 6, OPT_DECODE = 7,
          OPT_SEARCH = 8, OPT_FRIDGES = 9, OPT_HEALTH = 10, OPT_DEMAND = 11, OPT_ALLOC = 12, OPT_BOXES = 13,
          OPT_CALC = 14, OPT_TRIPS = 15, OPT_DISPATCH = 16, OPT_REPORT = 17, OPT_ADDUSER = 18, OPT_UNLOCK = 19,
          OPT_LISTUSERS = 20, OPT_LOGVIEW = 21, MAX_OPTION = 21;
const string OPT_TEXT[MAX_OPTION + 1] = {"", "Load / reload data files", "View stock", "Add a batch", "Edit vials of a batch",
    "Delete a batch", "Undo last stock change", "Batch code decoder", "Search", "Fridge temperature monitor",
    "Expiry and stock health", "BHU priority and demand", "Run monthly allocation", "Cold box packing plan",
    "Box calculator", "Plan van trips", "Confirm dispatch", "Monthly report", "Admin: add user",
    "Admin: unlock user", "Admin: list users", "Admin: view audit log"};

// ========================= FUNCTION PROTOTYPES (grouped by module) =========================

// ----- MODULE 0: GENERAL HELPERS -----
string toUpperStr(const string& s);
string trimStr(const string& s);
string cleanField(const string& s);
bool containsText(const string& text, const string& part);
bool readLine(const string& prompt, string& out);
bool parseInt(const string& s, int& out);
int readInt(const string& prompt, int lo, int hi, int eofValue);
string monthFile(const string& prefix, int yymm);
bool fileExists(const string& name);
void showFile(const string& name);
int sumArray(const int* a, int len);
int ceilDiv(int a, int b);

// ----- MODULE 11: AUDIT TRAIL (writing part) -----
int lastSerial();
void logAction(const string& user, const string& action, const string& details);
void showLastLog();
void pushUndo(int* uType, int* uPos, string* uCode, int* uVial, int* uDay, int& uCnt,
              int type, int pos, const string& code, int vialsCount, int day);

// ----- MODULE 1: LOGIN AND ACCESS CONTROL -----
char shiftChar(char c);
string encodePassword(const string& pw);
int loadUsers(string* name, string* pass, char* role, int* fails);
void saveUsers(const string* name, const string* pass, const char* role, const int* fails, int n);
int findUser(const string* name, int n, const string& who);
string passwordPolicyError(const string& pw, const string& user);
string usernameError(const string& name, const string* uName, int n);
int tryLogin(const string& name, const string& pw, string* uName, string* uPass, char* uRole,
             int* uFail, int uCount, int& u);
int loginScreen(string* uName, string* uPass, char* uRole, int* uFail, int uCount, int& runFails, bool& needChange);
bool forcePasswordChange(int u, string* uName, string* uPass, char* uRole, int* uFail, int uCount);
int askMonth();
void addUserUI(const string& admin, string* uName, string* uPass, char* uRole, int* uFail, int& uCount);
void unlockUserUI(const string& admin, const string* uName, const string* uPass, const char* uRole, int* uFail, int uCount);
void listUsers(const string* uName, const char* uRole, const int* uFail, int uCount);

// ----- MODULE 2: BATCH CODE DECODER -----
string normalizeCode(const string& raw);
int decodeBatchQ(const string& rawCode, string* supplier, int* vaccine, int* expiryYYMM, int* fridge, char* check);
int vaccineOfCode(const string& code);
int fridgeOfCode(const string& code);
int expiryMonthsOfCode(const string& code);
void decoderUI();

// ----- MODULE 3: INVENTORY REGISTRY -----
int findCode(const string* codes, int n, const string& code);
void saveInventory(const string* codes, const int* vials, const int* days, int n);
void insertAt(string*& codes, int*& vials, int*& days, int& n, int pos, const string& code, int v, int d);
void removeAt(string*& codes, int*& vials, int*& days, int& n, int pos);
void freeStock(string*& codes, int*& vials, int*& days, int& n);
bool loadInventory(string*& codes, int*& vials, int*& days, int& n, int& rejected);
void printTableHeader();
void printBatchRow(const string& code, int vialsCount, int day);
void showStock(const string* codes, const int* vials, const int* days, int n);
string askValidCode();
void addBatchUI(const string& user, string*& codes, int*& vials, int*& days, int& n,
                int* uType, int* uPos, string* uCode, int* uVial, int* uDay, int& uCnt);
void editBatchUI(const string& user, const string* codes, int* vials, const int* days, int n,
                 int* uType, int* uPos, string* uCode, int* uVial, int* uDay, int& uCnt);
void deleteBatchUI(const string& user, string*& codes, int*& vials, int*& days, int& n,
                   int* uType, int* uPos, string* uCode, int* uVial, int* uDay, int& uCnt);
void undoUI(const string& user, string*& codes, int*& vials, int*& days, int& n,
            int* uType, int* uPos, string* uCode, int* uVial, int* uDay, int& uCnt);

// ----- MODULE 5: COLD ROOM TEMPERATURE MONITOR -----
int repairRow(double* row, bool* repairedRow);
bool outsideSafe(double t);
int rowStatus(const double* row, int failed);
bool loadTemps(double temps[][NUM_READ], bool repaired[][NUM_READ], int* failedCnt, int* fStat);
int getFridgeStatus(const int* fStat, int fridge);
void rowStats(const double* row, int len, double* mn, double* mx, double* avg);
int hottestSlot(const double temps[][NUM_READ], double* avgOut);
string slotClock(int slot);
void showFridges(const double temps[][NUM_READ], const bool repaired[][NUM_READ], const int* failedCnt, const int* fStat);

// ----- MODULE 6: EXPIRY AND STOCK HEALTH -----
int monthsLeft(const string& code, int curYYMM);
int expiryClass(int months);
int batchState(const string& code, int vialsCount, int day, int curYYMM, const int* fStat);
void computeUsable(const string* codes, const int* vials, const int* days, int n, int curYYMM,
                   const int* fStat, int* usable, int* quarantined);
void showHealth(const string* codes, const int* vials, const int* days, int n, int curYYMM, const int* fStat);

// ----- MODULE 4: SMART SEARCH -----
bool matchPatternQ(const string& pat, size_t pi, const string& s, size_t si);
bool matchesStatus(const string& want, const string& code, int vialsCount, int curYYMM, const int* fStat);
void searchUI(const string* codes, const int* vials, const int* days, int n, int curYYMM, const int* fStat);

// ----- MODULE 7: BHU REGISTRY AND DEMAND TABLE -----
int loadBhus(string* name, int* pop, int* days);
bool loadRequests(int demand[][NUM_VAC]);
void computeNeed(const int demand[][NUM_VAC], int need[][NUM_VAC]);
void computeScores(const int* pop, const int* days, int* score);
void sortOrder(int* order, const int* score);
int printMatrix(const string& title, const int m[][NUM_VAC], const string* bhuName);
void showDemand(const string* bhuName, const int* score, const int* order, const int demand[][NUM_VAC], const int need[][NUM_VAC]);

// ----- MODULE 8: ALLOCATION ENGINE -----
bool giveFirst(int a, int b, const string* codes, const int* days, const int* fStat);
void buildTakeOrder(const string* codes, const int* vials, const int* days, int n, int curYYMM, const int* fStat,
                    int takeOrder[][MAX_BATCH], int* takeCount);
int serveRequest(int needed, int& avail, const int* takeRow, int takeCount, int* remain, int* planRow, int* gave);
void runAllocation(const string* codes, const int* vials, const int* days, int n, int curYYMM, const int* fStat,
                   const int* order, const int need[][NUM_VAC], int* reserve,
                   int given[][NUM_VAC], int aStat[][NUM_VAC], int plan[][MAX_BATCH]);
void writeAllocation(ostream& out, int curYYMM, const string* bhuName, const int* order, const int* reserve,
                     const int demand[][NUM_VAC], const int need[][NUM_VAC], const int given[][NUM_VAC],
                     const int aStat[][NUM_VAC], const int plan[][MAX_BATCH], const string* codes, int n);
void batchTotals(const int plan[][MAX_BATCH], int n, int* out);

// ----- MODULE 9: COLD BOX PACKING -----
void packFrostQ(int vialsLeft, int level, int boxesUsed, int* cur, int* best, int& bestBoxCount, int& bestEmpty, int total);
int packBest(int vialsCount, int* used, int* empty);
void printBoxLine(ostream& out, const string& label, int vialsCount);
void describeBoxes(ostream& out, const string* bhuName, const int* order, const int given[][NUM_VAC]);
void boxCalculatorUI();

// ----- MODULE 10: TRIP AND ROUTE PLANNER -----
bool loadDistances(double dist[][NUM_NODES]);
void searchRoute(const double dist[][NUM_NODES], const int* stops, int k, int depth, int last, double km,
                 bool* used, int* cur, int* best, double& bestKm);
void bestRouteFor(const double dist[][NUM_NODES], const int* stops, int k, int* route, double* kmOut);
int planTrips(const int given[][NUM_VAC], const int* order, const double dist[][NUM_NODES],
              int tripStops[][NUM_BHU], int* tripLen, int* tripVials, double* tripKm, double* tripHrs, int* tripSpecial);
void showTrips(ostream& out, const string* bhuName, int tripCount, const int tripStops[][NUM_BHU], const int* tripLen,
               const int* tripVials, const double* tripKm, const double* tripHrs, const int* tripSpecial);
void writeDispatch(ostream& out, int curYYMM, const string* bhuName, const int* order, const int given[][NUM_VAC],
                   int tripCount, const int tripStops[][NUM_BHU], const int* tripLen, const int* tripVials,
                   const double* tripKm, const double* tripHrs, const int* tripSpecial);
void dispatchUI(const string& user, int curYYMM, const string* codes, int* vials, const int* days, int n,
                const string* bhuName, const int* order, const int given[][NUM_VAC], const int plan[][MAX_BATCH],
                int tripCount, const int tripStops[][NUM_BHU], const int* tripLen, const int* tripVials,
                const double* tripKm, const double* tripHrs, const int* tripSpecial);

// ----- MODULE 12: REPORTS AND RANKINGS -----
void sortFillPtrs(const double** p, int len, const double* base, const int* score);
void sortDosePtrs(const int** p, int len);
void reportPart1(ostream& out, const string* codes, const int* vials, const int* days, int n, int curYYMM,
                 const int* fStat, const int* reserve);
void reportPart3(ostream& out, const string* bhuName, const int* score, const int given[][NUM_VAC], const int need[][NUM_VAC]);
void reportPart5(ostream& out, const string* codes, const int* vials, int n);
void writeReport(ostream& out, int curYYMM, const string* codes, const int* vials, const int* days, int n,
                 const int* fStat, const int* reserve, const string* bhuName, const int* score,
                 const int given[][NUM_VAC], const int need[][NUM_VAC], int tripCount, const double* tripKm, bool allocDone);
void reportUI(const string& user, int curYYMM, const string* codes, const int* vials, const int* days, int n,
              const int* fStat, int* reserve, const string* bhuName, const int* score,
              const int given[][NUM_VAC], const int need[][NUM_VAC], int tripCount, const double* tripKm, bool allocDone);

// ----- MODULE 13: MENU AND INTEGRATION -----
bool loadAll(string*& codes, int*& vials, int*& days, int& n, double temps[][NUM_READ], bool repaired[][NUM_READ],
             int* failedCnt, int* fStat, string* bhuName, int* bhuPop, int* bhuDays, int* score, int* order,
             int demand[][NUM_VAC], int need[][NUM_VAC], double dist[][NUM_NODES]);
bool optionAllowed(char role, int opt);
void showMenu(char role);
void stockOption(int opt, const string& user, string*& codes, int*& vials, int*& days, int& n,
                 int* uType, int* uPos, string* uCode, int* uVial, int* uDay, int& uCnt, bool allocDone);
void allocateUI(const string& user, int curYYMM, const string* codes, const int* vials, const int* days, int n,
                const int* fStat, const string* bhuName, const int* order, const int demand[][NUM_VAC],
                const int need[][NUM_VAC], int* reserve, int given[][NUM_VAC], int aStat[][NUM_VAC],
                int plan[][MAX_BATCH], bool& allocDone);
void planOption(int opt, const string& user, int curYYMM, const string* codes, int* vials, const int* days, int n,
                const string* bhuName, const int* order, const int given[][NUM_VAC], const int plan[][MAX_BATCH],
                const double dist[][NUM_NODES], bool allocDone, int& tripCount, int tripStops[][NUM_BHU],
                int* tripLen, int* tripVials, double* tripKm, double* tripHrs, int* tripSpecial,
                bool& tripsPlanned, bool& dispatched);
void clearPlanTables(int given[][NUM_VAC], int aStat[][NUM_VAC], int* reserve);
void runMenu(int me, int curYYMM, string* uName, string* uPass, char* uRole, int* uFail, int& uCount);
int startProgram();

// ========================= FUNCTIONS =========================
// ===== MODULE 0: GENERAL HELPERS =====

// Returns s in capital letters. s: text. Returns: new string.
string toUpperStr(const string& s) {
    string r = s;
    for (size_t i = 0; i < r.size(); i++) r[i] = (char)toupper((unsigned char)r[i]);
    return r;
}

// Removes spaces and tabs at both ends. s: text. Returns: trimmed copy.
string trimStr(const string& s) {
    size_t a = 0, b = s.size();
    while (a < b && isspace((unsigned char)s[a])) a++;
    while (b > a && isspace((unsigned char)s[b - 1])) b--;
    return s.substr(a, b - a);
}

// Replaces the log separator and line breaks so one field stays on one line. s: text. Returns: clean copy.
string cleanField(const string& s) {
    string r = s;
    for (size_t i = 0; i < r.size(); i++)
        if (r[i] == '|' || r[i] == '\n' || r[i] == '\r') r[i] = '/';
    return r;
}

// True when part appears anywhere in text, ignoring capitals (own loop, no find()). Returns: bool.
bool containsText(const string& text, const string& part) {
    string t = toUpperStr(text), p = toUpperStr(part);
    if (p.empty()) return true;
    if (p.size() > t.size()) return false;
    for (size_t i = 0; i + p.size() <= t.size(); i++) {
        size_t j = 0;
        while (j < p.size() && t[i + j] == p[j]) j++;
        if (j == p.size()) return true;
    }
    return false;
}

// Prints a prompt and reads one line. prompt: text to show; out: the line typed. Returns: false at end of input.
bool readLine(const string& prompt, string& out) {
    cout << prompt;
    if (!getline(cin, out)) return false;
    if (!out.empty() && out[out.size() - 1] == '\r') out.erase(out.size() - 1);
    return true;
}

// Converts text to a whole number without exceptions. s: text; out: the number. Returns: true if s is a valid number.
bool parseInt(const string& s, int& out) {
    size_t i = 0;
    bool neg = false;
    if (s.empty()) return false;
    if (s[0] == '-') { neg = true; i = 1; }
    if (i >= s.size() || s.size() - i > MAX_INT_DIGITS) return false;
    int v = 0;
    for (; i < s.size(); i++) {
        if (!isdigit((unsigned char)s[i])) return false;
        v = v * DECIMAL_BASE + (s[i] - '0');
    }
    out = neg ? -v : v;
    return true;
}

// Asks until a whole number from lo to hi is typed. eofValue is returned if input ends. Returns: the number.
int readInt(const string& prompt, int lo, int hi, int eofValue) {
    string line;
    int v = 0;
    while (true) {
        if (!readLine(prompt, line)) return eofValue;
        if (parseInt(trimStr(line), v) && v >= lo && v <= hi) return v;
        cout << "  Please type a whole number from " << lo << " to " << hi << ".\n";
    }
}

// Builds a monthly file name such as allocation_2612.txt. prefix: start of name; yymm: month. Returns: file name.
string monthFile(const string& prefix, int yymm) {
    return prefix + to_string(yymm) + ".txt";
}

// Checks whether a file can be opened. name: file name. Returns: true if it exists.
bool fileExists(const string& name) {
    ifstream f(name.c_str());
    return f.good();
}

// Copies a text file to the screen. name: file name. Returns: nothing.
void showFile(const string& name) {
    ifstream f(name.c_str());
    string line;
    while (getline(f, line)) cout << line << "\n";
}

// Adds the values of an array through a pointer. a: first element; len: count. Returns: the sum.
int sumArray(const int* a, int len) {
    int s = 0;
    for (int i = 0; i < len; i++) s += *(a + i);
    return s;
}

// Rounds a division up. a: top; b: bottom (above 0). Returns: ceiling of a / b.
int ceilDiv(int a, int b) {
    return (a + b - 1) / b;
}

// ===== MODULE 11: AUDIT TRAIL (writing part) =====

// Reads the audit file and finds the number of its last serial. Returns: last serial, 0 if none.
int lastSerial() {
    ifstream in(AUDIT_FILE.c_str());
    string line;
    int last = 0;
    while (getline(in, line)) {
        if (line.size() > 1 && line[0] == 'T') {
            int v = 0;
            size_t i = 1;
            while (i < line.size() && isdigit((unsigned char)line[i])) { v = v * DECIMAL_BASE + (line[i] - '0'); i++; }
            if (i > 1) last = v;
        }
    }
    return last;
}

// Appends one line SERIAL|user|action|details to audit_log.txt. Returns: nothing.
void logAction(const string& user, const string& action, const string& details) {
    string s = to_string(lastSerial() + 1);
    while ((int)s.size() < SERIAL_DIGITS) s = "0" + s;
    ofstream out(AUDIT_FILE.c_str(), ios::app);
    out << "T" << s << "|" << cleanField(user) << "|" << action << "|" << cleanField(details) << "\n";
}

// Shows the last LOG_SHOW lines of the audit file, oldest first. Returns: nothing.
void showLastLog() {
    ifstream in(AUDIT_FILE.c_str());
    string ring[LOG_SHOW], line;
    int total = 0;
    while (getline(in, line)) { ring[total % LOG_SHOW] = line; total++; }
    if (total == 0) { cout << "The audit log is empty.\n"; return; }
    int shown = total < LOG_SHOW ? total : LOG_SHOW;
    cout << "--- Last " << shown << " log lines (oldest first) ---\n";
    for (int k = total - shown; k < total; k++) cout << ring[k % LOG_SHOW] << "\n";
}

// Stores one stock change in the undo arrays (oldest dropped when full). Returns: nothing.
void pushUndo(int* uType, int* uPos, string* uCode, int* uVial, int* uDay, int& uCnt,
              int type, int pos, const string& code, int vialsCount, int day) {
    if (uCnt == UNDO_SIZE) {
        for (int i = 1; i < UNDO_SIZE; i++) {
            uType[i - 1] = uType[i]; uPos[i - 1] = uPos[i]; uCode[i - 1] = uCode[i];
            uVial[i - 1] = uVial[i]; uDay[i - 1] = uDay[i];
        }
        uCnt--;
    }
    uType[uCnt] = type; uPos[uCnt] = pos; uCode[uCnt] = code; uVial[uCnt] = vialsCount; uDay[uCnt] = day;
    uCnt++;
}

// ===== MODULE 1: LOGIN AND ACCESS CONTROL =====

// Moves one character forward (letters 3, digits 3, wrap-around). c: character. Returns: encoded character.
char shiftChar(char c) {
    if (c >= 'a' && c <= 'z') return (char)('a' + (c - 'a' + SHIFT_STEP) % ALPHABET);
    if (c >= 'A' && c <= 'Z') return (char)('A' + (c - 'A' + SHIFT_STEP) % ALPHABET);
    if (c >= '0' && c <= '9') return (char)('0' + (c - '0' + SHIFT_STEP) % DECIMAL_BASE);
    return c;
}

// Encodes a password the way users.txt stores it. pw: plain text. Returns: encoded text.
string encodePassword(const string& pw) {
    string r = pw;
    for (size_t i = 0; i < r.size(); i++) r[i] = shiftChar(r[i]);
    return r;
}

// Reads users.txt into parallel arrays. Returns: number of users (0 if the file is missing).
int loadUsers(string* name, string* pass, char* role, int* fails) {
    ifstream in(USERS_FILE.c_str());
    int n = 0;
    string r;
    while (n < MAX_USERS && (in >> name[n] >> pass[n] >> r >> fails[n])) {
        role[n] = r.empty() ? 'V' : (char)toupper((unsigned char)r[0]);
        n++;
    }
    return n;
}

// Rewrites users.txt from the arrays. Returns: nothing.
void saveUsers(const string* name, const string* pass, const char* role, const int* fails, int n) {
    ofstream out(USERS_FILE.c_str());
    for (int i = 0; i < n; i++) out << name[i] << " " << pass[i] << " " << role[i] << " " << fails[i] << "\n";
}

// Finds a username ignoring capitals. who: typed name. Returns: index or -1.
int findUser(const string* name, int n, const string& who) {
    for (int i = 0; i < n; i++)
        if (toUpperStr(name[i]) == toUpperStr(who)) return i;
    return -1;
}

// Checks the password policy. pw: new password; user: username. Returns: "" if valid, else the broken rule.
string passwordPolicyError(const string& pw, const string& user) {
    if ((int)pw.size() < PASS_MIN || (int)pw.size() > PASS_MAX) return "length must be 8 to 14 characters";
    bool up = false, low = false, dig = false, spec = false;
    for (size_t i = 0; i < pw.size(); i++) {
        unsigned char c = (unsigned char)pw[i];
        if (isspace(c)) return "no spaces allowed";
        if (isupper(c)) up = true;
        else if (islower(c)) low = true;
        else if (isdigit(c)) dig = true;
        else if (PASS_SPECIALS.find((char)c) != string::npos) spec = true;
    }
    if (!up) return "needs a capital letter";
    if (!low) return "needs a small letter";
    if (!dig) return "needs a digit";
    if (!spec) return "needs one of @ # $ %";
    if (!user.empty() && containsText(pw, user)) return "must not contain the username";
    return "";
}

// Checks a new username. name: typed name; uName/n: existing users. Returns: "" if valid, else the reason.
string usernameError(const string& name, const string* uName, int n) {
    if ((int)name.size() < USER_MIN) return "username too short (minimum 3 characters)";
    if ((int)name.size() > USER_MAX) return "username too long (maximum 12 characters)";
    for (size_t i = 0; i < name.size(); i++)
        if (isspace((unsigned char)name[i])) return "username must not contain spaces";
    if (findUser(uName, n, name) >= 0) return "username already exists";
    return "";
}

// Does one login attempt and prints the result. u receives the user index (-1 if unknown).
// Returns: LOGIN_OK, LOGIN_UNKNOWN, LOGIN_LOCKED or LOGIN_WRONG.
int tryLogin(const string& name, const string& pw, string* uName, string* uPass, char* uRole,
             int* uFail, int uCount, int& u) {
    u = findUser(uName, uCount, name);
    if (u < 0) {
        cout << "Wrong username or password.\n";
        logAction(name, "LOGIN-FAIL", "unknown username");
        return LOGIN_UNKNOWN;
    }
    if (uFail[u] >= MAX_FAILS) {
        cout << "This account is LOCKED. Ask the Admin to unlock it.\n";
        logAction(uName[u], "LOCKED", "login refused, account locked");
        return LOGIN_LOCKED;
    }
    if (encodePassword(pw) != uPass[u]) {
        uFail[u]++;
        saveUsers(uName, uPass, uRole, uFail, uCount);
        logAction(uName[u], "LOGIN-FAIL", "wrong password, failed attempts " + to_string(uFail[u]));
        if (uFail[u] >= MAX_FAILS) {
            cout << "Wrong password. The account is now LOCKED.\n";
            logAction(uName[u], "LOCKED", "locked after " + to_string(MAX_FAILS) + " failed attempts");
        } else {
            cout << "Wrong password. Attempts left before lock: " << (MAX_FAILS - uFail[u]) << "\n";
        }
        return LOGIN_WRONG;
    }
    uFail[u] = 0;
    saveUsers(uName, uPass, uRole, uFail, uCount);
    logAction(uName[u], "LOGIN", string("role ") + uRole[u]);
    cout << APP_BANNER << " " << uName[u] << "\n";
    return LOGIN_OK;
}

// Login screen. runFails counts failed tries in this whole run. needChange is set when the typed password
// breaks the policy. Returns: user index, or -1 when too many failures (or input ended).
int loginScreen(string* uName, string* uPass, char* uRole, int* uFail, int uCount, int& runFails, bool& needChange) {
    string name, pw;
    needChange = false;
    while (runFails < MAX_RUN_FAILS) {
        if (!readLine("Username: ", name) || !readLine("Password: ", pw)) break;
        int u = -1;
        int res = tryLogin(trimStr(name), pw, uName, uPass, uRole, uFail, uCount, u);
        if (res == LOGIN_OK) {
            needChange = (passwordPolicyError(pw, uName[u]) != "");
            return u;
        }
        runFails++;
        if (runFails < MAX_RUN_FAILS) cout << "Failed tries left in this run: " << (MAX_RUN_FAILS - runFails) << "\n";
    }
    cout << "Too many failed tries (or no more input). The program is closing.\n";
    return -1;
}

// Makes the user set a policy-valid password before the menu. u: user index. Returns: false if input ended.
bool forcePasswordChange(int u, string* uName, string* uPass, char* uRole, int* uFail, int uCount) {
    string pw;
    cout << "Your password does not follow the current policy. You must set a new one.\n"
         << "Rules: 8-14 characters, capital, small letter, digit, one of @ # $ %, no spaces, no username.\n";
    while (true) {
        if (!readLine("New password: ", pw)) return false;
        string err = passwordPolicyError(pw, uName[u]);
        if (err != "") { cout << "  Refused: " << err << "\n"; continue; }
        uPass[u] = encodePassword(pw);
        saveUsers(uName, uPass, uRole, uFail, uCount);
        logAction(uName[u], "PASSWORD-CHANGE", "forced change after login");
        cout << "Password changed.\n";
        return true;
    }
}

// Asks for the current month until it is valid (year 25-30, month 01-12). Returns: YYMM, or -1 if input ended.
int askMonth() {
    string s;
    while (true) {
        if (!readLine("Current month as YYMM (for example 2612): ", s)) return -1;
        s = trimStr(s);
        int v = 0;
        bool ok = (s.size() == YYMM_LEN) && parseInt(s, v) && s[0] != '-';
        if (ok && v / MONTHS_PER_YEAR_BASE >= YEAR_MIN && v / MONTHS_PER_YEAR_BASE <= YEAR_MAX &&
            v % MONTHS_PER_YEAR_BASE >= 1 && v % MONTHS_PER_YEAR_BASE <= MONTHS_IN_YEAR) return v;
        cout << "  Invalid. Year must be 25 to 30 and month 01 to 12.\n";
    }
}

// Admin: adds a user after checking name and password. Returns: nothing.
void addUserUI(const string& admin, string* uName, string* uPass, char* uRole, int* uFail, int& uCount) {
    string name, role, pw;
    if (uCount >= MAX_USERS) { cout << "The user list is full.\n"; return; }
    if (!readLine("New username (3-12 characters): ", name)) return;
    name = trimStr(name);
    string err = usernameError(name, uName, uCount);
    if (err != "") { cout << "Refused: " << err << ".\n"; return; }
    if (!readLine("Role (A = Admin, S = Storekeeper, V = Viewer): ", role)) return;
    role = toUpperStr(trimStr(role));
    if (role != "A" && role != "S" && role != "V") { cout << "Refused: role must be A, S or V.\n"; return; }
    while (true) {
        if (!readLine("Starting password: ", pw)) return;
        err = passwordPolicyError(pw, name);
        if (err == "") break;
        cout << "  Refused: " << err << "\n";
    }
    uName[uCount] = name; uPass[uCount] = encodePassword(pw); uRole[uCount] = role[0]; uFail[uCount] = 0;
    uCount++;
    saveUsers(uName, uPass, uRole, uFail, uCount);
    logAction(admin, "USER-ADD", "user " + name + " role " + role);
    cout << "User " << name << " added.\n";
}

// Admin: unlocks a locked user (failed attempts back to 0). Returns: nothing.
void unlockUserUI(const string& admin, const string* uName, const string* uPass, const char* uRole, int* uFail, int uCount) {
    string name;
    if (!readLine("Username to unlock: ", name)) return;
    int u = findUser(uName, uCount, trimStr(name));
    if (u < 0) { cout << "No such user.\n"; return; }
    if (uFail[u] < MAX_FAILS) { cout << "That account is not locked.\n"; return; }
    uFail[u] = 0;
    saveUsers(uName, uPass, uRole, uFail, uCount);
    logAction(admin, "UNLOCK", "user " + uName[u]);
    cout << "User " << uName[u] << " unlocked.\n";
}

// Admin: lists username, role and failed attempts (never the password). Returns: nothing.
void listUsers(const string* uName, const char* uRole, const int* uFail, int uCount) {
    cout << left << setw(14) << "Username" << setw(6) << "Role" << "Attempts\n";
    for (int i = 0; i < uCount; i++)
        cout << left << setw(14) << uName[i] << setw(6) << uRole[i] << uFail[i]
             << (uFail[i] >= MAX_FAILS ? "  (LOCKED)" : "") << "\n";
}

// ===== MODULE 2: BATCH CODE DECODER =====

// Trims a code and converts it to capitals. raw: typed code. Returns: normalised code.
string normalizeCode(const string& raw) {
    return toUpperStr(trimStr(raw));
}

// Decodes and validates a batch code. Returns: ERR_NONE or the FIRST error found
// (FORMAT, SUPPLIER, VACCINE, MONTH, FRIDGE, CHECK). The five parts come back through the pointers:
// supplier, vaccine number 1-5, expiry as YYMM, fridge number 1-6, check letter (the CORRECT letter on a CHECK error).
int decodeBatchQ(const string& rawCode, string* supplier, int* vaccine, int* expiryYYMM, int* fridge, char* check) {
    string c = normalizeCode(rawCode);
    if ((int)c.size() != CODE_LEN || c[HYPHEN_1] != '-' || c[HYPHEN_2] != '-' ||
        c[HYPHEN_3] != '-' || c[HYPHEN_4] != '-') return ERR_FORMAT;
    for (int i = 0; i < SUPPLIER_LEN; i++)
        if (!isalpha((unsigned char)c[i])) return ERR_SUPPLIER;
    if (c[4] != 'V' || !isdigit((unsigned char)c[5]) || !isdigit((unsigned char)c[6])) return ERR_VACCINE;
    int vac = (c[5] - '0') * DECIMAL_BASE + (c[6] - '0');
    if (vac < 1 || vac > NUM_VAC) return ERR_VACCINE;
    for (int i = 8; i <= 11; i++)
        if (!isdigit((unsigned char)c[i])) return ERR_MONTH;
    int mm = (c[10] - '0') * DECIMAL_BASE + (c[11] - '0');
    if (mm < 1 || mm > MONTHS_IN_YEAR) return ERR_MONTH;
    if (c[13] != 'F' || !isdigit((unsigned char)c[14])) return ERR_FRIDGE;
    int fr = c[14] - '0';
    if (fr < 1 || fr > NUM_FRIDGE) return ERR_FRIDGE;
    int sum = 0;
    for (int i = 0; i < CODE_LEN - 1; i++)
        if (isdigit((unsigned char)c[i])) sum += c[i] - '0';
    char expect = (char)('A' + sum % ALPHABET);
    *check = expect;
    if (c[CODE_LEN - 1] != expect) return ERR_CHECK;
    *supplier = c.substr(0, SUPPLIER_LEN);
    *vaccine = vac;
    *expiryYYMM = ((c[8] - '0') * DECIMAL_BASE + (c[9] - '0')) * MONTHS_PER_YEAR_BASE + mm;
    *fridge = fr;
    return ERR_NONE;
}

// Vaccine index 0-4 of a VALID code. code: normalised code. Returns: index.
int vaccineOfCode(const string& code) {
    return (code[5] - '0') * DECIMAL_BASE + (code[6] - '0') - 1;
}

// Fridge number 1-6 of a VALID code. Returns: fridge number.
int fridgeOfCode(const string& code) {
    return code[14] - '0';
}

// Expiry of a VALID code as total months (year x 12 + month). Returns: months.
int expiryMonthsOfCode(const string& code) {
    int yy = (code[8] - '0') * DECIMAL_BASE + (code[9] - '0');
    int mm = (code[10] - '0') * DECIMAL_BASE + (code[11] - '0');
    return yy * MONTHS_IN_YEAR + mm;
}

// Decoder menu option: asks for a code and explains it. Returns: nothing.
void decoderUI() {
    string raw, sup;
    int vac = 0, exp = 0, fr = 0;
    char chk = ' ';
    if (!readLine("Batch code: ", raw)) return;
    int e = decodeBatchQ(raw, &sup, &vac, &exp, &fr, &chk);
    if (e == ERR_NONE) {
        cout << "Valid: Supplier " << sup << ", " << VAC_NAME[vac - 1] << ", expires "
             << MONTH_NAME[exp % MONTHS_PER_YEAR_BASE - 1] << " " << (YEAR_BASE + exp / MONTHS_PER_YEAR_BASE)
             << ", Fridge " << fr << "\n";
        cout << "Saved form: " << normalizeCode(raw) << "\n";
    } else {
        cout << "Invalid: " << ERR_NAME[e] << " error";
        if (e == ERR_CHECK) cout << ", the correct check letter is " << chk;
        cout << "\n";
    }
}

// ===== MODULE 3: INVENTORY REGISTRY =====

// Finds a batch code in the stock. codes/n: stock; code: normalised code. Returns: index or -1.
int findCode(const string* codes, int n, const string& code) {
    for (int i = 0; i < n; i++)
        if (*(codes + i) == code) return i;
    return -1;
}

// Rewrites the whole inventory.txt (count first). Returns: nothing.
void saveInventory(const string* codes, const int* vials, const int* days, int n) {
    ofstream out(INVENTORY_FILE.c_str());
    out << n << "\n";
    for (int i = 0; i < n; i++) out << codes[i] << " " << vials[i] << " " << days[i] << "\n";
}

// Grows the arrays by one and puts a batch at position pos (new arrays, copy, free old). Returns: nothing.
void insertAt(string*& codes, int*& vials, int*& days, int& n, int pos, const string& code, int v, int d) {
    if (pos > n) pos = n;
    string* nc = new string[n + 1];
    int* nv = new int[n + 1];
    int* nd = new int[n + 1];
    int j = 0;
    for (int i = 0; i <= n; i++) {
        if (i == pos) { nc[i] = code; nv[i] = v; nd[i] = d; }
        else { nc[i] = codes[j]; nv[i] = vials[j]; nd[i] = days[j]; j++; }
    }
    delete[] codes; delete[] vials; delete[] days;
    codes = nc; vials = nv; days = nd;
    n++;
}

// Shrinks the arrays by one, removing position pos (new arrays, copy, free old). Returns: nothing.
void removeAt(string*& codes, int*& vials, int*& days, int& n, int pos) {
    string* nc = new string[n - 1];
    int* nv = new int[n - 1];
    int* nd = new int[n - 1];
    int j = 0;
    for (int i = 0; i < n; i++) {
        if (i == pos) continue;
        nc[j] = codes[i]; nv[j] = vials[i]; nd[j] = days[i];
        j++;
    }
    delete[] codes; delete[] vials; delete[] days;
    codes = nc; vials = nv; days = nd;
    n--;
}

// Frees the three stock arrays and makes them empty. Returns: nothing.
void freeStock(string*& codes, int*& vials, int*& days, int& n) {
    delete[] codes; delete[] vials; delete[] days;
    codes = new string[0]; vials = new int[0]; days = new int[0];
    n = 0;
}

// Loads inventory.txt: validates codes (Module 2), merges duplicates, writes bad lines to rejected.txt.
// rejected receives how many lines were rejected. Returns: false if the file is missing or unreadable.
bool loadInventory(string*& codes, int*& vials, int*& days, int& n, int& rejected) {
    freeStock(codes, vials, days, n);
    rejected = 0;
    ofstream rej(REJECTED_FILE.c_str());
    ifstream in(INVENTORY_FILE.c_str());
    int count = 0;
    if (!in || !(in >> count) || count < 0) return false;
    string* tc = new string[count];
    int* tv = new int[count];
    int* td = new int[count];
    int loaded = 0;
    for (int i = 0; i < count; i++) {
        string raw, sup;
        int v = 0, d = 0, vac = 0, exp = 0, fr = 0;
        char chk = ' ';
        if (!(in >> raw >> v >> d)) break;
        string code = normalizeCode(raw);
        int e = decodeBatchQ(code, &sup, &vac, &exp, &fr, &chk);
        if (e != ERR_NONE) { rej << raw << " | " << ERR_NAME[e] << "\n"; rejected++; continue; }
        if (v < 0 || d < DAY_MIN || d > DAY_MAX) { rej << raw << " | NUMBERS (vials or day invalid)\n"; rejected++; continue; }
        int at = findCode(tc, loaded, code);
        if (at >= 0) { tv[at] += v; if (d < td[at]) td[at] = d; continue; }
        if (loaded >= MAX_BATCH) { rej << raw << " | CAPACITY (more than " << MAX_BATCH << " batches)\n"; rejected++; continue; }
        tc[loaded] = code; tv[loaded] = v; td[loaded] = d; loaded++;
    }
    delete[] codes; delete[] vials; delete[] days;
    codes = new string[loaded]; vials = new int[loaded]; days = new int[loaded];
    for (int i = 0; i < loaded; i++) { codes[i] = tc[i]; vials[i] = tv[i]; days[i] = td[i]; }
    n = loaded;
    delete[] tc; delete[] tv; delete[] td;
    return true;
}

// Prints the heading of the stock table. Returns: nothing.
void printTableHeader() {
    cout << left << setw(20) << "Code" << setw(21) << "Vaccine" << right << setw(7) << "Vials"
         << setw(8) << "Doses" << setw(6) << "Day" << setw(8) << "Fridge" << "\n";
    cout << string(70, '-') << "\n";
}

// Prints one row of the stock table. code/vials/day: the batch. Returns: nothing.
void printBatchRow(const string& code, int vialsCount, int day) {
    int v = vaccineOfCode(code);
    cout << left << setw(20) << code << setw(21) << VAC_NAME[v] << right
         << setw(7) << (vialsCount == 0 ? string("EMPTY") : to_string(vialsCount))
         << setw(8) << vialsCount * VAC_DOSES[v] << setw(6) << day << setw(8) << fridgeOfCode(code);
    if (day == HOLD_DAY) cout << "  ON HOLD";
    cout << "\n";
}

// Shows the whole stock as a table. Returns: nothing.
void showStock(const string* codes, const int* vials, const int* days, int n) {
    if (n == 0) { cout << "The stock is empty.\n"; return; }
    printTableHeader();
    for (int i = 0; i < n; i++) printBatchRow(codes[i], vials[i], days[i]);
    cout << n << " batches.\n";
}

// Asks for a valid new code. Returns: the normalised code, or "" if cancelled/invalid.
string askValidCode() {
    string raw, sup;
    int vac = 0, exp = 0, fr = 0;
    char chk = ' ';
    if (!readLine("Batch code: ", raw)) return "";
    int e = decodeBatchQ(raw, &sup, &vac, &exp, &fr, &chk);
    if (e != ERR_NONE) {
        cout << "Invalid code: " << ERR_NAME[e] << " error";
        if (e == ERR_CHECK) cout << " (correct check letter is " << chk << ")";
        cout << "\n";
        return "";
    }
    return normalizeCode(raw);
}

// Menu: adds a batch (arrays grow by one), saves the file, records undo and log. Returns: nothing.
void addBatchUI(const string& user, string*& codes, int*& vials, int*& days, int& n,
                int* uType, int* uPos, string* uCode, int* uVial, int* uDay, int& uCnt) {
    if (n >= MAX_BATCH) { cout << "The stock is full (" << MAX_BATCH << " batches).\n"; return; }
    string code = askValidCode();
    if (code == "") return;
    if (findCode(codes, n, code) >= 0) { cout << "That batch exists already. Use Edit instead.\n"; return; }
    int v = readInt("Vials: ", 0, MAX_VIALS, -1);
    int d = readInt("Day received (1-31): ", DAY_MIN, DAY_MAX, -1);
    if (v < 0 || d < 0) return;
    insertAt(codes, vials, days, n, n, code, v, d);
    saveInventory(codes, vials, days, n);
    pushUndo(uType, uPos, uCode, uVial, uDay, uCnt, UNDO_ADD, n - 1, code, v, d);
    logAction(user, "ADD", code + " vials " + to_string(v) + " day " + to_string(d));
    cout << "Batch added and inventory.txt saved.\n";
}

// Menu: changes the vials of a batch, saves, records undo and log. Returns: nothing.
void editBatchUI(const string& user, const string* codes, int* vials, const int* days, int n,
                 int* uType, int* uPos, string* uCode, int* uVial, int* uDay, int& uCnt) {
    string raw;
    if (!readLine("Batch code to edit: ", raw)) return;
    int at = findCode(codes, n, normalizeCode(raw));
    if (at < 0) { cout << "No such batch.\n"; return; }
    int v = readInt("New number of vials: ", 0, MAX_VIALS, -1);
    if (v < 0) return;
    int old = vials[at];
    pushUndo(uType, uPos, uCode, uVial, uDay, uCnt, UNDO_EDIT, at, codes[at], old, days[at]);
    vials[at] = v;
    saveInventory(codes, vials, days, n);
    logAction(user, "EDIT", codes[at] + " vials " + to_string(old) + " -> " + to_string(v));
    cout << "Vials changed from " << old << " to " << v << ". inventory.txt saved.\n";
}

// Menu: deletes a batch, saves, records undo and log. Returns: nothing.
void deleteBatchUI(const string& user, string*& codes, int*& vials, int*& days, int& n,
                   int* uType, int* uPos, string* uCode, int* uVial, int* uDay, int& uCnt) {
    string raw;
    if (!readLine("Batch code to delete: ", raw)) return;
    string code = normalizeCode(raw);
    int at = findCode(codes, n, code);
    if (at < 0) { cout << "No such batch.\n"; return; }
    pushUndo(uType, uPos, uCode, uVial, uDay, uCnt, UNDO_DELETE, at, code, vials[at], days[at]);
    removeAt(codes, vials, days, n, at);
    saveInventory(codes, vials, days, n);
    logAction(user, "DELETE", code);
    cout << "Batch " << code << " deleted. inventory.txt saved.\n";
}

// Menu: reverses the newest of the last 5 stock changes, saves and logs it. Returns: nothing.
void undoUI(const string& user, string*& codes, int*& vials, int*& days, int& n,
            int* uType, int* uPos, string* uCode, int* uVial, int* uDay, int& uCnt) {
    if (uCnt == 0) { cout << "Nothing to undo.\n"; return; }
    uCnt--;
    int t = uType[uCnt], p = uPos[uCnt];
    string what;
    if (t == UNDO_ADD) {
        int at = findCode(codes, n, uCode[uCnt]);
        if (at >= 0) removeAt(codes, vials, days, n, at);
        what = "ADD of " + uCode[uCnt];
    } else if (t == UNDO_EDIT) {
        int at = findCode(codes, n, uCode[uCnt]);
        if (at >= 0) vials[at] = uVial[uCnt];
        what = "EDIT of " + uCode[uCnt];
    } else {
        insertAt(codes, vials, days, n, p, uCode[uCnt], uVial[uCnt], uDay[uCnt]);
        what = "DELETE of " + uCode[uCnt];
    }
    saveInventory(codes, vials, days, n);
    logAction(user, "UNDO", "reversed " + what);
    cout << "Undone: " << what << ". inventory.txt saved.\n";
}

// ===== MODULE 5: COLD ROOM TEMPERATURE MONITOR =====

// Replaces failed readings in one row (nearest real reading before and after; one side only = copy it).
// row: 12 readings; repairedRow: set true where repaired. Returns: how many readings failed.
int repairRow(double* row, bool* repairedRow) {
    bool bad[NUM_READ];
    double orig[NUM_READ];
    int cnt = 0;
    for (int j = 0; j < NUM_READ; j++) {
        orig[j] = row[j];
        bad[j] = (row[j] == SENSOR_FAIL_READING) || (row[j] < GLITCH_BELOW);
        repairedRow[j] = bad[j];
        if (bad[j]) cnt++;
    }
    for (int j = 0; j < NUM_READ; j++) {
        if (!bad[j]) continue;
        int b = j - 1;
        while (b >= 0 && bad[b]) b--;
        int a = j + 1;
        while (a < NUM_READ && bad[a]) a++;
        if (b >= 0 && a < NUM_READ) row[j] = (orig[b] + orig[a]) / 2.0;
        else if (b >= 0) row[j] = orig[b];
        else if (a < NUM_READ) row[j] = orig[a];
        else row[j] = 0.0;
    }
    return cnt;
}

// True when a temperature is outside the safe range (both ends are safe). t: reading. Returns: bool.
bool outsideSafe(double t) {
    return t < SAFE_LOW - EPS || t > SAFE_HIGH + EPS;
}

// Judges one repaired row. failed: number of failed readings. Returns: FR_OK, FR_WARN, FR_COMP or FR_SENSOR.
int rowStatus(const double* row, int failed) {
    if (failed >= FAIL_LIMIT) return FR_SENSOR;
    int run = 0;
    bool any = false;
    for (int j = 0; j < NUM_READ; j++) {
        if (row[j] > CRIT_HIGH + EPS) return FR_COMP;
        if (outsideSafe(row[j])) {
            any = true;
            run++;
            if (run >= BAD_RUN_LIMIT) return FR_COMP;
        } else run = 0;
    }
    return any ? FR_WARN : FR_OK;
}

// Loads temp_log.txt, repairs failed readings and judges every fridge. A missing or short file counts as
// failed sensors (fail-safe). Returns: true if the file was complete.
bool loadTemps(double temps[][NUM_READ], bool repaired[][NUM_READ], int* failedCnt, int* fStat) {
    ifstream in(TEMP_FILE.c_str());
    bool ok = in.good();
    for (int i = 0; i < NUM_FRIDGE; i++)
        for (int j = 0; j < NUM_READ; j++) {
            double t = SENSOR_FAIL_READING;
            if (ok && (in >> t)) temps[i][j] = t;
            else { ok = false; temps[i][j] = SENSOR_FAIL_READING; }
        }
    for (int i = 0; i < NUM_FRIDGE; i++) {
        failedCnt[i] = repairRow(temps[i], repaired[i]);
        fStat[i] = rowStatus(temps[i], failedCnt[i]);
    }
    return ok;
}

// Returns the status of any fridge. fStat: statuses of all fridges; fridge: number 1-6. Returns: status code.
int getFridgeStatus(const int* fStat, int fridge) {
    if (fridge < 1 || fridge > NUM_FRIDGE) return FR_SENSOR;
    return *(fStat + fridge - 1);
}

// Finds minimum, maximum and average of a row. Results come back through mn, mx and avg. Returns: nothing.
void rowStats(const double* row, int len, double* mn, double* mx, double* avg) {
    double sum = 0.0;
    *mn = row[0];
    *mx = row[0];
    for (int j = 0; j < len; j++) {
        if (row[j] < *mn) *mn = row[j];
        if (row[j] > *mx) *mx = row[j];
        sum += row[j];
    }
    *avg = sum / len;
}

// Finds the time slot with the highest average over all fridges. avgOut: that average. Returns: slot 0-11.
int hottestSlot(const double temps[][NUM_READ], double* avgOut) {
    int best = 0;
    double bestAvg = -1e9;
    for (int j = 0; j < NUM_READ; j++) {
        double s = 0.0;
        for (int i = 0; i < NUM_FRIDGE; i++) s += temps[i][j];
        s /= NUM_FRIDGE;
        if (s > bestAvg + EPS) { bestAvg = s; best = j; }
    }
    *avgOut = bestAvg;
    return best;
}

// Clock text such as 06:00 for a slot. slot: 0-11. Returns: text.
string slotClock(int slot) {
    int h = slot * READ_STEP_HOURS;
    return (h < DECIMAL_BASE ? "0" : "") + to_string(h) + ":00";
}

// Prints the fridge table, day lines and hottest time. Returns: nothing.
void showFridges(const double temps[][NUM_READ], const bool repaired[][NUM_READ], const int* failedCnt, const int* fStat) {
    cout << left << setw(7) << "Fridge" << right << setw(8) << "Min" << setw(8) << "Max" << setw(8) << "Avg"
         << setw(8) << "Failed" << "  " << left << setw(14) << "Status" << "Day line\n";
    cout << fixed << setprecision(2);
    for (int i = 0; i < NUM_FRIDGE; i++) {
        double mn, mx, av;
        rowStats(temps[i], NUM_READ, &mn, &mx, &av);
        string line = "";
        for (int j = 0; j < NUM_READ; j++) {
            double t = temps[i][j];
            if (repaired[i][j]) line += 'r';
            else if (t > CRIT_HIGH + EPS) line += '!';
            else if (t > SAFE_HIGH + EPS) line += '+';
            else if (t < SAFE_LOW - EPS) line += '-';
            else line += '.';
        }
        cout << left << setw(7) << (i + 1) << right << setw(8) << mn << setw(8) << mx << setw(8) << av
             << setw(8) << failedCnt[i] << "  " << left << setw(14) << FR_NAME[fStat[i]] << line << "\n";
    }
    double hv;
    int slot = hottestSlot(temps, &hv);
    cout << "Hottest time: " << slotClock(slot) << ", average " << hv << ".\n";
    cout.unsetf(ios::fixed);
    cout << setprecision(DEFAULT_PRECISION);
}

// ===== MODULE 6: EXPIRY AND STOCK HEALTH =====

// Months left for a batch: (expiry year x 12 + month) - (current year x 12 + month). Returns: months.
int monthsLeft(const string& code, int curYYMM) {
    int cur = (curYYMM / MONTHS_PER_YEAR_BASE) * MONTHS_IN_YEAR + curYYMM % MONTHS_PER_YEAR_BASE;
    return expiryMonthsOfCode(code) - cur;
}

// Expiry class from months left. Returns: EXP_EXPIRED, EXP_NEAR or EXP_OK.
int expiryClass(int months) {
    if (months <= 0) return EXP_EXPIRED;
    if (months <= NEAR_EXPIRY_MONTHS) return EXP_NEAR;
    return EXP_OK;
}

// Decides whether a batch is usable. Returns: ST_USABLE or the FIRST quarantine reason
// (ST_EXPIRED, ST_COMP, ST_SENSOR, ST_EMPTY, ST_HOLD).
int batchState(const string& code, int vialsCount, int day, int curYYMM, const int* fStat) {
    int fs = getFridgeStatus(fStat, fridgeOfCode(code));
    if (expiryClass(monthsLeft(code, curYYMM)) == EXP_EXPIRED) return ST_EXPIRED;
    if (fs == FR_COMP) return ST_COMP;
    if (fs == FR_SENSOR) return ST_SENSOR;
    if (vialsCount < 1) return ST_EMPTY;
    if (day == HOLD_DAY) return ST_HOLD;
    return ST_USABLE;
}

// Adds up usable and quarantined vials for every vaccine (arrays of 5, filled through pointers). Returns: nothing.
void computeUsable(const string* codes, const int* vials, const int* days, int n, int curYYMM,
                   const int* fStat, int* usable, int* quarantined) {
    for (int v = 0; v < NUM_VAC; v++) { usable[v] = 0; quarantined[v] = 0; }
    for (int i = 0; i < n; i++) {
        int v = vaccineOfCode(codes[i]);
        if (batchState(codes[i], vials[i], days[i], curYYMM, fStat) == ST_USABLE) usable[v] += vials[i];
        else quarantined[v] += vials[i];
    }
}

// Shows the batch health table and the per-vaccine summary. Returns: nothing.
void showHealth(const string* codes, const int* vials, const int* days, int n, int curYYMM, const int* fStat) {
    cout << left << setw(20) << "Code" << right << setw(7) << "Months" << "  " << left << setw(13) << "Expiry"
         << setw(14) << "Fridge" << "State\n" << string(78, '-') << "\n";
    for (int i = 0; i < n; i++) {
        int ml = monthsLeft(codes[i], curYYMM);
        int st = batchState(codes[i], vials[i], days[i], curYYMM, fStat);
        cout << left << setw(20) << codes[i] << right << setw(7) << ml << "  " << left << setw(13)
             << EXP_NAME[expiryClass(ml)] << setw(14) << FR_NAME[getFridgeStatus(fStat, fridgeOfCode(codes[i]))]
             << (st == ST_USABLE ? "USABLE" : "QUARANTINED (" + STATE_NAME[st] + ")") << "\n";
    }
    int usable[NUM_VAC], quar[NUM_VAC];
    computeUsable(codes, vials, days, n, curYYMM, fStat, usable, quar);
    cout << "\n" << left << setw(14) << "Vaccine" << right << setw(10) << "Usable" << setw(8) << "doses"
         << setw(14) << "Quarantined" << setw(8) << "doses" << "\n";
    for (int v = 0; v < NUM_VAC; v++)
        cout << left << setw(14) << VAC_SHORT[v] << right << setw(10) << usable[v] << setw(8) << usable[v] * VAC_DOSES[v]
             << setw(14) << quar[v] << setw(8) << quar[v] * VAC_DOSES[v] << "\n";
}

// ===== MODULE 4: SMART SEARCH =====

// Recursive wildcard match of the WHOLE text. pat: pattern (? = one character, * = any number);
// pi/si: positions; both strings must already be in capitals. Returns: true if it matches.
bool matchPatternQ(const string& pat, size_t pi, const string& s, size_t si) {
    if (pi == pat.size()) return si == s.size();
    if (pat[pi] == '*')
        return matchPatternQ(pat, pi + 1, s, si) || (si < s.size() && matchPatternQ(pat, pi, s, si + 1));
    if (si < s.size() && (pat[pi] == '?' || pat[pi] == s[si])) return matchPatternQ(pat, pi + 1, s, si + 1);
    return false;
}

// True when a batch has the wanted status word. Returns: bool.
bool matchesStatus(const string& want, const string& code, int vialsCount, int curYYMM, const int* fStat) {
    int ec = expiryClass(monthsLeft(code, curYYMM));
    int fs = getFridgeStatus(fStat, fridgeOfCode(code));
    if (want == "EXPIRED") return ec == EXP_EXPIRED;
    if (want == "NEAR-EXPIRY") return ec == EXP_NEAR;
    if (want == "OK") return ec == EXP_OK && fs == FR_OK;
    if (want == "WARNING") return fs == FR_WARN;
    if (want == "COMPROMISED") return fs == FR_COMP || fs == FR_SENSOR;
    if (want == "SENSOR-FAIL") return fs == FR_SENSOR;
    if (want == "EMPTY") return vialsCount == 0;
    return false;
}

// Menu: search by code part, pattern, vaccine name or status, then show a table and the count. Returns: nothing.
void searchUI(const string* codes, const int* vials, const int* days, int n, int curYYMM, const int* fStat) {
    cout << "Search by: 1 part of code, 2 pattern (? and *), 3 vaccine name, 4 status\n";
    int kind = readInt("Choice: ", 1, SEARCH_KINDS, 0);
    if (kind == 0) return;
    string text;
    if (!readLine("Search text: ", text)) return;
    text = trimStr(text);
    if (text == "") { cout << "Nothing to search for.\n"; return; }
    string up = toUpperStr(text);
    int matches = 0;
    for (int i = 0; i < n; i++) {
        bool hit = false;
        if (kind == 1) hit = containsText(codes[i], text);
        else if (kind == 2) hit = matchPatternQ(up, 0, toUpperStr(codes[i]), 0);
        else if (kind == 3) hit = containsText(VAC_NAME[vaccineOfCode(codes[i])], text);
        else hit = matchesStatus(up, codes[i], vials[i], curYYMM, fStat);
        if (!hit) continue;
        if (matches == 0) printTableHeader();
        printBatchRow(codes[i], vials[i], days[i]);
        matches++;
    }
    if (matches == 0) cout << "No batch matches \"" << text << "\".\n";
    else cout << "Matches: " << matches << "\n";
}

// ===== MODULE 7: BHU REGISTRY AND DEMAND TABLE =====

// Reads bhus.txt (index, name, population, days since delivery). Returns: how many BHUs were read.
int loadBhus(string* name, int* pop, int* days) {
    for (int b = 0; b < NUM_BHU; b++) { name[b] = "BHU" + to_string(b + 1); pop[b] = 0; days[b] = 0; }
    ifstream in(BHUS_FILE.c_str());
    int idx, p, d, cnt = 0;
    string nm;
    while (in >> idx >> nm >> p >> d) {
        if (idx < 1 || idx > NUM_BHU) continue;
        name[idx - 1] = nm; pop[idx - 1] = p; days[idx - 1] = d;
        cnt++;
    }
    return cnt;
}

// Reads requests.txt into the demand table (BHU rows x vaccine columns, in doses); repeated requests add up.
// Returns: true if the file could be opened.
bool loadRequests(int demand[][NUM_VAC]) {
    for (int b = 0; b < NUM_BHU; b++)
        for (int v = 0; v < NUM_VAC; v++) demand[b][v] = 0;
    ifstream in(REQUESTS_FILE.c_str());
    if (!in) return false;
    int b, v, d, lines = 0;
    while (lines < MAX_REQ_LINES && (in >> b >> v >> d)) {
        lines++;
        if (b >= 1 && b <= NUM_BHU && v >= 1 && v <= NUM_VAC && d > 0) demand[b - 1][v - 1] += d;
    }
    return true;
}

// Fills the vials-needed table: doses divided by doses per vial, rounded up. Returns: nothing.
void computeNeed(const int demand[][NUM_VAC], int need[][NUM_VAC]) {
    for (int b = 0; b < NUM_BHU; b++)
        for (int v = 0; v < NUM_VAC; v++) need[b][v] = ceilDiv(demand[b][v], VAC_DOSES[v]);
}

// Priority score = population / 1000 + 2 x days since last delivery. Returns: nothing (score filled).
void computeScores(const int* pop, const int* days, int* score) {
    for (int b = 0; b < NUM_BHU; b++) score[b] = pop[b] / POP_UNIT + DAYS_WEIGHT * days[b];
}

// Sorts BHU indexes: higher score first, equal scores smaller index first. Returns: nothing (order filled).
void sortOrder(int* order, const int* score) {
    for (int i = 0; i < NUM_BHU; i++) order[i] = i;
    for (int i = 1; i < NUM_BHU; i++) {
        int key = order[i], j = i - 1;
        while (j >= 0 && (score[order[j]] < score[key] || (score[order[j]] == score[key] && order[j] > key))) {
            order[j + 1] = order[j];
            j--;
        }
        order[j + 1] = key;
    }
}

// Prints one demand matrix with row and column totals. title: heading. Returns: the grand total.
int printMatrix(const string& title, const int m[][NUM_VAC], const string* bhuName) {
    cout << title << "\n" << left << setw(12) << "BHU" << right;
    for (int v = 0; v < NUM_VAC; v++) cout << setw(8) << VAC_SHORT[v];
    cout << setw(9) << "Total" << "\n";
    int colTot[NUM_VAC] = {0, 0, 0, 0, 0}, grand = 0;
    for (int b = 0; b < NUM_BHU; b++) {
        cout << left << setw(12) << bhuName[b] << right;
        for (int v = 0; v < NUM_VAC; v++) { cout << setw(8) << m[b][v]; colTot[v] += m[b][v]; }
        cout << setw(9) << sumArray(m[b], NUM_VAC) << "\n";
        grand += sumArray(m[b], NUM_VAC);
    }
    cout << left << setw(12) << "Total" << right;
    for (int v = 0; v < NUM_VAC; v++) cout << setw(8) << colTot[v];
    cout << setw(9) << grand << "\n\n";
    return grand;
}

// Shows serving order with scores and both demand tables. Returns: nothing.
void showDemand(const string* bhuName, const int* score, const int* order, const int demand[][NUM_VAC], const int need[][NUM_VAC]) {
    cout << "Serving order: ";
    for (int p = 0; p < NUM_BHU; p++)
        cout << bhuName[order[p]] << " (" << score[order[p]] << ")" << (p + 1 < NUM_BHU ? ", " : "\n");
    printMatrix("Demand in DOSES", demand, bhuName);
    int total = printMatrix("Demand in VIALS", need, bhuName);
    cout << "Total vials needed: " << total << "\n";
}

// ===== MODULE 8: ALLOCATION ENGINE =====

// Decides which of two batches gives vials first: WARNING-fridge batches first, then earlier expiry,
// then earlier received day, then lower index. Returns: true if a goes before b.
bool giveFirst(int a, int b, const string* codes, const int* days, const int* fStat) {
    int ga = getFridgeStatus(fStat, fridgeOfCode(codes[a])) == FR_WARN ? 0 : 1;
    int gb = getFridgeStatus(fStat, fridgeOfCode(codes[b])) == FR_WARN ? 0 : 1;
    if (ga != gb) return ga < gb;
    int ea = expiryMonthsOfCode(codes[a]), eb = expiryMonthsOfCode(codes[b]);
    if (ea != eb) return ea < eb;
    if (days[a] != days[b]) return days[a] < days[b];
    return a < b;
}

// For each vaccine lists the usable batches in the order they must give vials. Returns: nothing.
void buildTakeOrder(const string* codes, const int* vials, const int* days, int n, int curYYMM, const int* fStat,
                    int takeOrder[][MAX_BATCH], int* takeCount) {
    for (int v = 0; v < NUM_VAC; v++) {
        takeCount[v] = 0;
        for (int i = 0; i < n; i++) {
            if (vaccineOfCode(codes[i]) != v) continue;
            if (batchState(codes[i], vials[i], days[i], curYYMM, fStat) != ST_USABLE) continue;
            int j = takeCount[v]++;
            while (j > 0 && giveFirst(i, takeOrder[v][j - 1], codes, days, fStat)) { takeOrder[v][j] = takeOrder[v][j - 1]; j--; }
            takeOrder[v][j] = i;
        }
    }
}

// Serves one request: decides the status and takes vials from batches in order. avail: vials above reserve
// (reduced). planRow: vials taken per batch. gave: vials given (output). Returns: ST_FULL, ST_STOCKOUT, ST_DEFER or ST_PARTIAL.
int serveRequest(int needed, int& avail, const int* takeRow, int takeCount, int* remain, int* planRow, int* gave) {
    int status, give;
    if (avail >= needed) { status = AL_FULL; give = needed; }
    else if (avail <= 0) { status = AL_STOCKOUT; give = 0; }
    else if (avail < needed / DEFER_DIVISOR) { status = AL_DEFER; give = 0; }
    else { status = AL_PARTIAL; give = avail; }
    int left = give;
    for (int k = 0; k < takeCount && left > 0; k++) {
        int idx = takeRow[k];
        int take = left < remain[idx] ? left : remain[idx];
        planRow[idx] += take;
        remain[idx] -= take;
        left -= take;
    }
    avail -= give;
    *gave = give;
    return status;
}

// Builds the allocation plan in arrays only (stock is not changed). reserve: 10% per vaccine;
// given/aStat: vials given and status per BHU and vaccine; plan: vials per request slot and per batch. Returns: nothing.
void runAllocation(const string* codes, const int* vials, const int* days, int n, int curYYMM, const int* fStat,
                   const int* order, const int need[][NUM_VAC], int* reserve,
                   int given[][NUM_VAC], int aStat[][NUM_VAC], int plan[][MAX_BATCH]) {
    int usable[NUM_VAC], quar[NUM_VAC], avail[NUM_VAC], takeCount[NUM_VAC];
    int takeOrder[NUM_VAC][MAX_BATCH];
    int remain[MAX_BATCH];
    for (int s = 0; s < NUM_BHU * NUM_VAC; s++)
        for (int i = 0; i < MAX_BATCH; i++) plan[s][i] = 0;
    for (int i = 0; i < n; i++) remain[i] = vials[i];
    computeUsable(codes, vials, days, n, curYYMM, fStat, usable, quar);
    for (int v = 0; v < NUM_VAC; v++) { reserve[v] = usable[v] * RESERVE_PERCENT / PERCENT; avail[v] = usable[v] - reserve[v]; }
    buildTakeOrder(codes, vials, days, n, curYYMM, fStat, takeOrder, takeCount);
    for (int p = 0; p < NUM_BHU; p++) {
        int b = order[p];
        for (int v = 0; v < NUM_VAC; v++) {
            given[b][v] = 0;
            aStat[b][v] = AL_NONE;
            if (need[b][v] <= 0) continue;
            aStat[b][v] = serveRequest(need[b][v], avail[v], takeOrder[v], takeCount[v], remain,
                                       plan[b * NUM_VAC + v], &given[b][v]);
        }
    }
}

// Prints the reserve list and the full allocation table (used for screen and file). Returns: nothing.
void writeAllocation(ostream& out, int curYYMM, const string* bhuName, const int* order, const int* reserve,
                     const int demand[][NUM_VAC], const int need[][NUM_VAC], const int given[][NUM_VAC],
                     const int aStat[][NUM_VAC], const int plan[][MAX_BATCH], const string* codes, int n) {
    out << "ALLOCATION FOR MONTH " << curYYMM << "\n\nReserve (kept back, never given):\n";
    for (int v = 0; v < NUM_VAC; v++) out << "  " << VAC_NAME[v] << ": " << reserve[v] << " vials\n";
    out << "\n" << left << setw(10) << "BHU" << setw(13) << "Vaccine" << right << setw(7) << "Doses" << setw(8) << "Needed"
        << setw(7) << "Given" << "  " << left << setw(11) << "Status" << "Batches used\n";
    for (int p = 0; p < NUM_BHU; p++) {
        int b = order[p];
        for (int v = 0; v < NUM_VAC; v++) {
            if (need[b][v] <= 0) continue;
            out << left << setw(10) << bhuName[b] << setw(13) << VAC_SHORT[v] << right << setw(7) << demand[b][v]
                << setw(8) << need[b][v] << setw(7) << given[b][v] << "  " << left << setw(11) << AL_NAME[aStat[b][v]];
            string used = "";
            for (int i = 0; i < n; i++)
                if (plan[b * NUM_VAC + v][i] > 0) used += (used == "" ? "" : "; ") + codes[i] + ":" + to_string(plan[b * NUM_VAC + v][i]);
            out << (used == "" ? "-" : used) << "\n";
        }
    }
}

// Sums, for every batch, the vials given over all requests. Returns: nothing (out filled, n values).
void batchTotals(const int plan[][MAX_BATCH], int n, int* out) {
    for (int i = 0; i < n; i++) {
        out[i] = 0;
        for (int s = 0; s < NUM_BHU * NUM_VAC; s++) out[i] += plan[s][i];
    }
}

// ===== MODULE 9: COLD BOX PACKING =====

// Recursive search over how many boxes of each size to use. vialsLeft: vials not yet covered;
// level: box size being decided; cur/best: box counts; bestBoxCount/bestEmpty: best answer so far
// (fewest boxes, then fewest empty places); total: vials to pack. Returns: nothing.
void packFrostQ(int vialsLeft, int level, int boxesUsed, int* cur, int* best, int& bestBoxCount, int& bestEmpty, int total) {
    if (level == NUM_BOX_SIZES) {
        if (vialsLeft > 0) return;
        int cap = 0;
        for (int i = 0; i < NUM_BOX_SIZES; i++) cap += cur[i] * BOX_SIZE[i];
        int empty = cap - total;
        if (boxesUsed < bestBoxCount || (boxesUsed == bestBoxCount && empty < bestEmpty)) {
            bestBoxCount = boxesUsed;
            bestEmpty = empty;
            for (int i = 0; i < NUM_BOX_SIZES; i++) best[i] = cur[i];
        }
        return;
    }
    int maxK = vialsLeft > 0 ? ceilDiv(vialsLeft, BOX_SIZE[level]) : 0;
    for (int k = 0; k <= maxK; k++) {
        if (boxesUsed + k > bestBoxCount) break;
        cur[level] = k;
        packFrostQ(vialsLeft - k * BOX_SIZE[level], level + 1, boxesUsed + k, cur, best, bestBoxCount, bestEmpty, total);
    }
    cur[level] = 0;
}

// Finds the best boxes for a number of vials. used: boxes of each size (output); empty: empty places (output).
// Returns: number of boxes.
int packBest(int vialsCount, int* used, int* empty) {
    int cur[NUM_BOX_SIZES] = {0, 0, 0};
    int bestBoxCount = NO_SOLUTION, bestEmpty = NO_SOLUTION;
    for (int i = 0; i < NUM_BOX_SIZES; i++) used[i] = 0;
    *empty = 0;
    if (vialsCount <= 0) return 0;
    packFrostQ(vialsCount, 0, 0, cur, used, bestBoxCount, bestEmpty, vialsCount);
    *empty = bestEmpty;
    return bestBoxCount;
}

// Prints one line of boxes for a number of vials. label: heading text. Returns: nothing.
void printBoxLine(ostream& out, const string& label, int vialsCount) {
    int used[NUM_BOX_SIZES], empty = 0;
    int boxes = packBest(vialsCount, used, &empty);
    out << label << vialsCount << " vials -> ";
    if (boxes == 0) { out << "no boxes\n"; return; }
    bool first = true;
    for (int i = 0; i < NUM_BOX_SIZES; i++) {
        if (used[i] == 0) continue;
        out << (first ? "" : ", ") << used[i] << " " << BOX_NAME[i];
        first = false;
    }
    out << " (empty places " << empty << ")\n";
}

// Prints the box plan of every BHU that receives vials: OPV separately, all other vaccines together. Returns: nothing.
void describeBoxes(ostream& out, const string* bhuName, const int* order, const int given[][NUM_VAC]) {
    for (int p = 0; p < NUM_BHU; p++) {
        int b = order[p];
        int total = sumArray(given[b], NUM_VAC);
        if (total == 0) continue;
        out << bhuName[b] << ":\n";
        printBoxLine(out, "  OPV    : ", given[b][OPV_INDEX]);
        printBoxLine(out, "  Others : ", total - given[b][OPV_INDEX]);
    }
}

// Menu: asks for any number of vials and shows the best boxes. Returns: nothing.
void boxCalculatorUI() {
    int v = readInt("Number of vials: ", 0, MAX_VIALS, -1);
    if (v < 0) return;
    printBoxLine(cout, "", v);
}

// ===== MODULE 10: TRIP AND ROUTE PLANNER =====

// Reads the 6 x 6 distance table (kilometres). Returns: true if the whole table was read.
bool loadDistances(double dist[][NUM_NODES]) {
    ifstream in(DIST_FILE.c_str());
    bool ok = in.good();
    for (int i = 0; i < NUM_NODES; i++)
        for (int j = 0; j < NUM_NODES; j++) {
            double d = 0.0;
            if (ok && (in >> d)) dist[i][j] = d;
            else { ok = false; dist[i][j] = 0.0; }
        }
    return ok;
}

// Recursive search of every visiting order. stops: BHU indexes in priority order; k: number of stops;
// depth: stops placed so far; last: node of the last stop; km: distance so far; used/cur: work arrays;
// best/bestKm: shortest route found (only a strictly shorter route replaces it, so ties keep the order
// that visits higher-priority BHUs first). Returns: nothing.
void searchRoute(const double dist[][NUM_NODES], const int* stops, int k, int depth, int last, double km,
                 bool* used, int* cur, int* best, double& bestKm) {
    if (km > bestKm + EPS) return;
    if (depth == k) {
        double total = km + dist[last][0];
        if (total < bestKm - EPS) {
            bestKm = total;
            for (int i = 0; i < k; i++) best[i] = cur[i];
        }
        return;
    }
    for (int i = 0; i < k; i++) {
        if (used[i]) continue;
        used[i] = true;
        cur[depth] = stops[i];
        searchRoute(dist, stops, k, depth + 1, stops[i] + 1, km + dist[last][stops[i] + 1], used, cur, best, bestKm);
        used[i] = false;
    }
}

// Finds the shortest round trip for some stops. route: stops in visiting order (output); kmOut: its length. Returns: nothing.
void bestRouteFor(const double dist[][NUM_NODES], const int* stops, int k, int* route, double* kmOut) {
    bool used[NUM_BHU];
    int cur[NUM_BHU];
    double bestKm = 1e18;
    for (int i = 0; i < NUM_BHU; i++) { used[i] = false; cur[i] = 0; }
    searchRoute(dist, stops, k, 0, 0, 0.0, used, cur, route, bestKm);
    *kmOut = bestKm;
}

// Plans all trips: fills trips by priority until 90 vials would be passed, finds routes, and shortens a
// multi-stop trip taking more than 8 hours by removing its last-added BHU. Returns: number of trips.
int planTrips(const int given[][NUM_VAC], const int* order, const double dist[][NUM_NODES],
              int tripStops[][NUM_BHU], int* tripLen, int* tripVials, double* tripKm, double* tripHrs, int* tripSpecial) {
    int wait[NUM_BHU], bhuVials[NUM_BHU], w = 0;
    for (int b = 0; b < NUM_BHU; b++) bhuVials[b] = sumArray(given[b], NUM_VAC);
    for (int p = 0; p < NUM_BHU; p++)
        if (bhuVials[order[p]] > 0) wait[w++] = order[p];
    int pos = 0, trips = 0;
    while (pos < w) {
        int len = 1, load = bhuVials[wait[pos]];
        while (pos + len < w && load + bhuVials[wait[pos + len]] <= VAN_CAPACITY) { load += bhuVials[wait[pos + len]]; len++; }
        double km = 0.0, hrs = 0.0;
        while (true) {
            bestRouteFor(dist, wait + pos, len, tripStops[trips], &km);
            hrs = km / VAN_KMPH_Z + STOP_HOURS * len;
            if (len > 1 && hrs > MAX_TRIP_HOURS) { len--; load -= bhuVials[wait[pos + len]]; }
            else break;
        }
        tripLen[trips] = len; tripVials[trips] = load; tripKm[trips] = km; tripHrs[trips] = hrs;
        tripSpecial[trips] = (len == 1 && hrs > MAX_TRIP_HOURS) ? 1 : 0;
        pos += len;
        trips++;
    }
    return trips;
}

// Prints every trip: stops by name, vials, km, hours and mark (screen and file). Returns: nothing.
void showTrips(ostream& out, const string* bhuName, int tripCount, const int tripStops[][NUM_BHU], const int* tripLen,
               const int* tripVials, const double* tripKm, const double* tripHrs, const int* tripSpecial) {
    if (tripCount == 0) { out << "No trips needed: no BHU receives vials.\n"; return; }
    out << fixed << setprecision(2);
    for (int t = 0; t < tripCount; t++) {
        out << "Trip " << (t + 1) << ": Depot";
        for (int s = 0; s < tripLen[t]; s++) out << " -> " << bhuName[tripStops[t][s]];
        out << " -> Depot | vials " << tripVials[t] << " | " << tripKm[t] << " km | " << tripHrs[t] << " hours"
            << (tripSpecial[t] ? " | SPECIAL VAN" : "") << "\n";
    }
    out.unsetf(ios::fixed);
    out << setprecision(DEFAULT_PRECISION);
}

// Writes dispatch_YYMM.txt: boxes per BHU and all trips. Returns: nothing.
void writeDispatch(ostream& out, int curYYMM, const string* bhuName, const int* order, const int given[][NUM_VAC],
                   int tripCount, const int tripStops[][NUM_BHU], const int* tripLen, const int* tripVials,
                   const double* tripKm, const double* tripHrs, const int* tripSpecial) {
    out << "DISPATCH FOR MONTH " << curYYMM << "\n\nBOXES\n";
    describeBoxes(out, bhuName, order, given);
    out << "\nTRIPS\n";
    showTrips(out, bhuName, tripCount, tripStops, tripLen, tripVials, tripKm, tripHrs, tripSpecial);
}

// Confirms dispatch: subtracts given vials from batches, saves inventory.txt, writes dispatch file, logs it.
// Returns: nothing.
void dispatchUI(const string& user, int curYYMM, const string* codes, int* vials, const int* days, int n,
                const string* bhuName, const int* order, const int given[][NUM_VAC], const int plan[][MAX_BATCH],
                int tripCount, const int tripStops[][NUM_BHU], const int* tripLen, const int* tripVials,
                const double* tripKm, const double* tripHrs, const int* tripSpecial) {
    string ans;
    if (!readLine("Confirm dispatch and update the stock? (y/n): ", ans)) return;
    if (toUpperStr(trimStr(ans)) != "Y") { cout << "Dispatch cancelled.\n"; return; }
    int taken[MAX_BATCH];
    batchTotals(plan, n, taken);
    for (int i = 0; i < n; i++) vials[i] -= taken[i];
    saveInventory(codes, vials, days, n);
    ofstream out(monthFile(DISPATCH_PREFIX, curYYMM).c_str());
    writeDispatch(out, curYYMM, bhuName, order, given, tripCount, tripStops, tripLen, tripVials, tripKm, tripHrs, tripSpecial);
    int total = 0;
    for (int t = 0; t < tripCount; t++) total += tripVials[t];
    logAction(user, "DISPATCH", to_string(tripCount) + " trips, " + to_string(total) + " vials, file " + monthFile(DISPATCH_PREFIX, curYYMM));
    cout << "Dispatch confirmed. Stock updated, inventory.txt and " << monthFile(DISPATCH_PREFIX, curYYMM) << " saved.\n";
}

// ===== MODULE 12: REPORTS AND RANKINGS =====

// Sorts an array of pointers to fill rates: highest first, ties by higher priority score, then smaller index.
// base: start of the fill-rate array (to find an element's index). Returns: nothing.
void sortFillPtrs(const double** p, int len, const double* base, const int* score) {
    for (int i = 1; i < len; i++) {
        const double* key = p[i];
        int j = i - 1;
        while (j >= 0) {
            double a = *p[j], b = *key;
            int ia = (int)(p[j] - base), ib = (int)(key - base);
            bool keyFirst = (b > a + EPS) || (fabs(a - b) <= EPS && (score[ib] > score[ia] || (score[ib] == score[ia] && ib < ia)));
            if (!keyFirst) break;
            p[j + 1] = p[j];
            j--;
        }
        p[j + 1] = key;
    }
}

// Sorts an array of pointers to doses: highest first, ties by smaller index. base: start of the doses array. Returns: nothing.
void sortDosePtrs(const int** p, int len) {
    for (int i = 1; i < len; i++) {
        const int* key = p[i];
        int j = i - 1;
        while (j >= 0 && (*p[j] < *key || (*p[j] == *key && p[j] > key))) { p[j + 1] = p[j]; j--; }
        p[j + 1] = key;
    }
}

// Report part 1: usable, reserved and quarantined vials per vaccine, also in doses. Returns: nothing.
void reportPart1(ostream& out, const string* codes, const int* vials, const int* days, int n, int curYYMM,
                 const int* fStat, const int* reserve) {
    int usable[NUM_VAC], quar[NUM_VAC];
    computeUsable(codes, vials, days, n, curYYMM, fStat, usable, quar);
    out << "PART 1 - STOCK BY VACCINE (vials / doses)\n" << left << setw(14) << "Vaccine" << right << setw(10) << "Usable"
        << setw(8) << "doses" << setw(10) << "Reserved" << setw(8) << "doses" << setw(13) << "Quarantined" << setw(8) << "doses" << "\n";
    for (int v = 0; v < NUM_VAC; v++)
        out << left << setw(14) << VAC_SHORT[v] << right << setw(10) << usable[v] << setw(8) << usable[v] * VAC_DOSES[v]
            << setw(10) << reserve[v] << setw(8) << reserve[v] * VAC_DOSES[v] << setw(13) << quar[v]
            << setw(8) << quar[v] * VAC_DOSES[v] << "\n";
}

// Report part 3: BHUs ranked by fill rate using an array of pointers (the original arrays stay unchanged). Returns: nothing.
void reportPart3(ostream& out, const string* bhuName, const int* score, const int given[][NUM_VAC], const int need[][NUM_VAC]) {
    double fill[NUM_BHU];
    const double* rankP[NUM_BHU];
    for (int b = 0; b < NUM_BHU; b++) {
        int nd = sumArray(need[b], NUM_VAC);
        fill[b] = nd > 0 ? (double)sumArray(given[b], NUM_VAC) / nd * PERCENT : 0.0;
        rankP[b] = &fill[b];
    }
    sortFillPtrs(rankP, NUM_BHU, fill, score);
    out << "PART 3 - BHU FILL RATE RANKING\n" << fixed << setprecision(2);
    for (int r = 0; r < NUM_BHU; r++) {
        int b = (int)(rankP[r] - fill);
        out << (r + 1) << ". " << left << setw(10) << bhuName[b] << right << setw(8) << *rankP[r] << " %  (given "
            << sumArray(given[b], NUM_VAC) << " of " << sumArray(need[b], NUM_VAC) << " vials, score " << score[b] << ")\n";
    }
    out.unsetf(ios::fixed);
    out << setprecision(DEFAULT_PRECISION);
}

// Report part 5: all batches ranked by doses held (pointers into a doses array; stock order unchanged). Returns: nothing.
void reportPart5(ostream& out, const string* codes, const int* vials, int n) {
    int* dosesArr = new int[n];
    const int** rankP = new const int*[n];
    for (int i = 0; i < n; i++) { dosesArr[i] = vials[i] * VAC_DOSES[vaccineOfCode(codes[i])]; rankP[i] = &dosesArr[i]; }
    sortDosePtrs(rankP, n);
    out << "PART 5 - BATCHES RANKED BY DOSES HELD\n";
    for (int r = 0; r < n; r++) {
        int i = (int)(rankP[r] - dosesArr);
        out << (r + 1) << ". " << left << setw(20) << codes[i] << right << setw(7) << *rankP[r] << " doses (" << vials[i] << " vials)\n";
    }
    delete[] dosesArr;
    delete[] rankP;
}

// Writes the whole monthly report (used for screen and file). allocDone/tripCount tell what was planned. Returns: nothing.
void writeReport(ostream& out, int curYYMM, const string* codes, const int* vials, const int* days, int n,
                 const int* fStat, const int* reserve, const string* bhuName, const int* score,
                 const int given[][NUM_VAC], const int need[][NUM_VAC], int tripCount, const double* tripKm, bool allocDone) {
    out << "COLD CHAIN MONTHLY REPORT " << curYYMM << "\n";
    if (!allocDone) out << "(Allocation was not run in this session: fill rates are 0 and reserve is calculated from usable stock.)\n";
    out << "\n";
    reportPart1(out, codes, vials, days, n, curYYMM, fStat, reserve);
    out << "\nPART 2 - FRIDGE STATUS\n";
    for (int f = 1; f <= NUM_FRIDGE; f++) out << "Fridge " << f << ": " << FR_NAME[getFridgeStatus(fStat, f)] << "\n";
    out << "\n";
    reportPart3(out, bhuName, score, given, need);
    double km = 0.0;
    for (int t = 0; t < tripCount; t++) km += tripKm[t];
    out << "\nPART 4 - TOTAL KM DRIVEN\n" << fixed << setprecision(2) << km << " km\n";
    out.unsetf(ios::fixed);
    out << setprecision(DEFAULT_PRECISION) << "\n";
    reportPart5(out, codes, vials, n);
    out << REPORT_SEAL << "\n";
}

// Menu: writes report_YYMM.txt and shows the same on screen, then logs it. Returns: nothing.
void reportUI(const string& user, int curYYMM, const string* codes, const int* vials, const int* days, int n,
              const int* fStat, int* reserve, const string* bhuName, const int* score,
              const int given[][NUM_VAC], const int need[][NUM_VAC], int tripCount, const double* tripKm, bool allocDone) {
    if (!allocDone) {
        int usable[NUM_VAC], quar[NUM_VAC];
        computeUsable(codes, vials, days, n, curYYMM, fStat, usable, quar);
        for (int v = 0; v < NUM_VAC; v++) reserve[v] = usable[v] * RESERVE_PERCENT / PERCENT;
    }
    string name = monthFile(REPORT_PREFIX, curYYMM);
    ofstream out(name.c_str());
    writeReport(out, curYYMM, codes, vials, days, n, fStat, reserve, bhuName, score, given, need, tripCount, tripKm, allocDone);
    out.close();
    writeReport(cout, curYYMM, codes, vials, days, n, fStat, reserve, bhuName, score, given, need, tripCount, tripKm, allocDone);
    logAction(user, "REPORT", name);
    cout << "(saved to " << name << ")\n";
}

// ===== MODULE 13: MENU AND INTEGRATION =====

// Loads all six input files and says what was found. Returns: true if inventory.txt was read.
bool loadAll(string*& codes, int*& vials, int*& days, int& n, double temps[][NUM_READ], bool repaired[][NUM_READ],
             int* failedCnt, int* fStat, string* bhuName, int* bhuPop, int* bhuDays, int* score, int* order,
             int demand[][NUM_VAC], int need[][NUM_VAC], double dist[][NUM_NODES]) {
    int rejected = 0;
    bool okInv = loadInventory(codes, vials, days, n, rejected);
    if (!okInv) cout << "WARNING: " << INVENTORY_FILE << " is missing or unreadable. The stock is empty.\n";
    else cout << n << " batches loaded, " << rejected << " line(s) rejected (see " << REJECTED_FILE << ").\n";
    if (!loadTemps(temps, repaired, failedCnt, fStat))
        cout << "WARNING: " << TEMP_FILE << " is missing or incomplete. Missing readings count as sensor failures.\n";
    if (loadBhus(bhuName, bhuPop, bhuDays) < NUM_BHU) cout << "WARNING: " << BHUS_FILE << " is missing or has fewer than 5 BHUs.\n";
    if (!loadRequests(demand)) cout << "WARNING: " << REQUESTS_FILE << " is missing. There are no requests.\n";
    if (!loadDistances(dist)) cout << "WARNING: " << DIST_FILE << " is missing or incomplete. Distances count as 0.\n";
    computeNeed(demand, need);
    computeScores(bhuPop, bhuDays, score);
    sortOrder(order, score);
    return okInv;
}

// True if a role may use a menu option. role: A, S or V; opt: option number. Returns: bool.
bool optionAllowed(char role, int opt) {
    if (role == 'A') return true;
    if (role == 'S') return opt <= OPT_REPORT;
    return opt == OPT_SEARCH || opt == OPT_REPORT;
}

// Prints only the options the role may use. Returns: nothing.
void showMenu(char role) {
    cout << "\n===== COLD CHAIN MENU =====\n" << right;
    for (int o = 1; o <= MAX_OPTION; o++)
        if (optionAllowed(role, o)) cout << setw(3) << o << ". " << OPT_TEXT[o] << "\n";
    cout << "  0. Logout\n";
}

// Options 2-6: view stock and change it. Stock is frozen after allocation. Returns: nothing.
void stockOption(int opt, const string& user, string*& codes, int*& vials, int*& days, int& n,
                 int* uType, int* uPos, string* uCode, int* uVial, int* uDay, int& uCnt, bool allocDone) {
    if (opt == OPT_VIEW) { showStock(codes, vials, days, n); return; }
    if (allocDone) { cout << "The stock is frozen: allocation for this month has been made.\n"; return; }
    if (opt == OPT_ADD) addBatchUI(user, codes, vials, days, n, uType, uPos, uCode, uVial, uDay, uCnt);
    else if (opt == OPT_EDIT) editBatchUI(user, codes, vials, days, n, uType, uPos, uCode, uVial, uDay, uCnt);
    else if (opt == OPT_DELETE) deleteBatchUI(user, codes, vials, days, n, uType, uPos, uCode, uVial, uDay, uCnt);
    else undoUI(user, codes, vials, days, n, uType, uPos, uCode, uVial, uDay, uCnt);
}

// Menu: runs the allocation once a month, shows and saves it. Returns: nothing.
void allocateUI(const string& user, int curYYMM, const string* codes, const int* vials, const int* days, int n,
                const int* fStat, const string* bhuName, const int* order, const int demand[][NUM_VAC],
                const int need[][NUM_VAC], int* reserve, int given[][NUM_VAC], int aStat[][NUM_VAC],
                int plan[][MAX_BATCH], bool& allocDone) {
    string file = monthFile(ALLOC_PREFIX, curYYMM);
    if (allocDone || fileExists(file)) {
        cout << "Allocation can run only once a month. It was already done; here is " << file << ":\n\n";
        showFile(file);
        return;
    }
    runAllocation(codes, vials, days, n, curYYMM, fStat, order, need, reserve, given, aStat, plan);
    allocDone = true;
    writeAllocation(cout, curYYMM, bhuName, order, reserve, demand, need, given, aStat, plan, codes, n);
    ofstream out(file.c_str());
    writeAllocation(out, curYYMM, bhuName, order, reserve, demand, need, given, aStat, plan, codes, n);
    logAction(user, "ALLOCATE", "month " + to_string(curYYMM) + ", file " + file);
    cout << "\n(saved to " << file << ")\n";
}

// Options 12-16 after allocation: packing, box calculator, trips and dispatch. Returns: nothing.
void planOption(int opt, const string& user, int curYYMM, const string* codes, int* vials, const int* days, int n,
                const string* bhuName, const int* order, const int given[][NUM_VAC], const int plan[][MAX_BATCH],
                const double dist[][NUM_NODES], bool allocDone, int& tripCount, int tripStops[][NUM_BHU],
                int* tripLen, int* tripVials, double* tripKm, double* tripHrs, int* tripSpecial,
                bool& tripsPlanned, bool& dispatched) {
    if (opt == OPT_CALC) { boxCalculatorUI(); return; }
    if (!allocDone) { cout << "Run the allocation first (option " << OPT_ALLOC << ").\n"; return; }
    if (opt == OPT_BOXES) { describeBoxes(cout, bhuName, order, given); return; }
    if (opt == OPT_TRIPS) {
        tripCount = planTrips(given, order, dist, tripStops, tripLen, tripVials, tripKm, tripHrs, tripSpecial);
        tripsPlanned = true;
        showTrips(cout, bhuName, tripCount, tripStops, tripLen, tripVials, tripKm, tripHrs, tripSpecial);
        return;
    }
    if (!tripsPlanned) { cout << "Plan the trips first (option " << OPT_TRIPS << ").\n"; return; }
    if (dispatched) { cout << "This month's dispatch was already confirmed.\n"; return; }
    dispatchUI(user, curYYMM, codes, vials, days, n, bhuName, order, given, plan, tripCount, tripStops, tripLen,
               tripVials, tripKm, tripHrs, tripSpecial);
    dispatched = fileExists(monthFile(DISPATCH_PREFIX, curYYMM));
}

// Clears the allocation and trip tables so reports are valid before any allocation. Returns: nothing.
void clearPlanTables(int given[][NUM_VAC], int aStat[][NUM_VAC], int* reserve) {
    for (int b = 0; b < NUM_BHU; b++)
        for (int v = 0; v < NUM_VAC; v++) { given[b][v] = 0; aStat[b][v] = AL_NONE; }
    for (int v = 0; v < NUM_VAC; v++) reserve[v] = 0;
}

// The menu of one logged-in user; returns at logout. All data lives here and travels by parameters. Returns: nothing.
void runMenu(int me, int curYYMM, string* uName, string* uPass, char* uRole, int* uFail, int& uCount) {
    string user = uName[me];
    char role = uRole[me];
    string* codes = new string[0]; int* vials = new int[0]; int* days = new int[0]; int n = 0;
    int uType[UNDO_SIZE], uPos[UNDO_SIZE], uVial[UNDO_SIZE], uDay[UNDO_SIZE], uCnt = 0; string uCode[UNDO_SIZE];
    double temps[NUM_FRIDGE][NUM_READ], dist[NUM_NODES][NUM_NODES], tripKm[MAX_TRIPS], tripHrs[MAX_TRIPS];
    bool repaired[NUM_FRIDGE][NUM_READ];
    int failedCnt[NUM_FRIDGE], fStat[NUM_FRIDGE];
    string bhuName[NUM_BHU];
    int bhuPop[NUM_BHU], bhuDays[NUM_BHU], score[NUM_BHU], order[NUM_BHU], reserve[NUM_VAC];
    int demand[NUM_BHU][NUM_VAC], need[NUM_BHU][NUM_VAC], given[NUM_BHU][NUM_VAC], aStat[NUM_BHU][NUM_VAC];
    int plan[NUM_BHU * NUM_VAC][MAX_BATCH];
    int tripStops[MAX_TRIPS][NUM_BHU], tripLen[MAX_TRIPS], tripVials[MAX_TRIPS], tripSpecial[MAX_TRIPS], tripCount = 0;
    bool loaded = false, allocDone = false, tripsPlanned = false, dispatched = false;
    clearPlanTables(given, aStat, reserve);
    while (true) {
        showMenu(role);
        int opt = readInt("Choice: ", 0, MAX_OPTION, 0);
        if (opt == 0) break;
        if (!optionAllowed(role, opt)) { cout << "Your role is not allowed to use that option.\n"; continue; }
        bool needsData = (opt != OPT_LOAD && opt != OPT_DECODE && opt != OPT_CALC && opt < OPT_ADDUSER);
        if (opt == OPT_LOAD && allocDone) { cout << "Reloading is blocked after allocation.\n"; continue; }
        if ((opt == OPT_LOAD) || (needsData && !loaded)) {
            loadAll(codes, vials, days, n, temps, repaired, failedCnt, fStat, bhuName, bhuPop, bhuDays, score, order, demand, need, dist);
            loaded = true; uCnt = 0;
            if (opt == OPT_LOAD) continue;
        }
        if (opt >= OPT_VIEW && opt <= OPT_UNDO) stockOption(opt, user, codes, vials, days, n, uType, uPos, uCode, uVial, uDay, uCnt, allocDone);
        else if (opt == OPT_DECODE) decoderUI();
        else if (opt == OPT_SEARCH) searchUI(codes, vials, days, n, curYYMM, fStat);
        else if (opt == OPT_FRIDGES) showFridges(temps, repaired, failedCnt, fStat);
        else if (opt == OPT_HEALTH) showHealth(codes, vials, days, n, curYYMM, fStat);
        else if (opt == OPT_DEMAND) showDemand(bhuName, score, order, demand, need);
        else if (opt == OPT_ALLOC) allocateUI(user, curYYMM, codes, vials, days, n, fStat, bhuName, order, demand, need, reserve, given, aStat, plan, allocDone);
        else if (opt == OPT_REPORT) reportUI(user, curYYMM, codes, vials, days, n, fStat, reserve, bhuName, score, given, need, tripCount, tripKm, allocDone);
        else if (opt == OPT_ADDUSER) addUserUI(user, uName, uPass, uRole, uFail, uCount);
        else if (opt == OPT_UNLOCK) unlockUserUI(user, uName, uPass, uRole, uFail, uCount);
        else if (opt == OPT_LISTUSERS) listUsers(uName, uRole, uFail, uCount);
        else if (opt == OPT_LOGVIEW) showLastLog();
        else planOption(opt, user, curYYMM, codes, vials, days, n, bhuName, order, given, plan, dist, allocDone, tripCount,
                        tripStops, tripLen, tripVials, tripKm, tripHrs, tripSpecial, tripsPlanned, dispatched);
    }
    delete[] codes; delete[] vials; delete[] days;
}

// Starts the program: loads users, then repeats login -> month -> menu until the run ends. Returns: exit code.
int startProgram() {
    string uName[MAX_USERS], uPass[MAX_USERS];
    char uRole[MAX_USERS];
    int uFail[MAX_USERS], runFails = 0;
    int uCount = loadUsers(uName, uPass, uRole, uFail);
    if (uCount == 0) { cout << "Cannot start: " << USERS_FILE << " is missing or empty.\n"; return 1; }
    while (true) {
        bool needChange = false;
        int me = loginScreen(uName, uPass, uRole, uFail, uCount, runFails, needChange);
        if (me < 0) break;
        if (needChange && !forcePasswordChange(me, uName, uPass, uRole, uFail, uCount)) break;
        int cur = askMonth();
        if (cur < 0) break;
        runMenu(me, cur, uName, uPass, uRole, uFail, uCount);
        cout << "Logged out.\n\n";
    }
    return 0;
}

// Program entry: only starts the login and menu loop. Returns: exit code.
int main() {
    return startProgram();
}