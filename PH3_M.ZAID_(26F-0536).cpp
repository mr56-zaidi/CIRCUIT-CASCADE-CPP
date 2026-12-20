#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;
// ---------- Board ----------
const int ROWS = 8;
const int COLS = 8;
const int CELLS = ROWS * COLS;          // 64

// ---------- Tile types ----------
const int STRAIGHT = 0;
const int CORNER = 1;
const int TEE = 2;                      // T-junction
const int CROSS = 3;
const int SOURCE = 4;                   // fixed
const int BATTERY = 5;                  // fixed
const int TILE_TYPES = 6;
const char TILE_CODE[TILE_TYPES] = { 'I', 'L', 'T', 'X', 'S', 'B' };

// ---------- Directions ----------
const int DIRS = 4;
const int UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3;
const int ROW_STEP[DIRS] = { -1, 0, 1, 0 };
const int COL_STEP[DIRS] = { 0, 1, 0, -1 };
const char DIR_LETTER[DIRS] = { 'U', 'R', 'D', 'L' };

// Open sides of each tile at rotation 0, in the order UP, RIGHT, DOWN, LEFT.
const bool BASE_OPEN[TILE_TYPES][DIRS] = {
	{ true,  false, true,  false },   // STRAIGHT (rotation 0 = vertical)
	{ true,  true,  false, false },   // CORNER   (rotation 0 = up and right)
	{ true,  true,  true,  false },   // TEE      (rotation 0 = closed on the left)
	{ true,  true,  true,  true },    // CROSS
	{ true,  true,  true,  true },    // SOURCE
	{ true,  true,  true,  true }     // BATTERY
};

// ---------- Random tiles: chance out of 100 for STRAIGHT, CORNER, TEE, CROSS ----------
const int GEN_WEIGHT[4] = { 30, 35, 25, 10 };

// ---------- Rules ----------
const int MAX_STAGES = 10;              // at most 10 cascade stages after one move
const int MAX_MULTIPLIER = 3;           // stage multiplier: 1, 2, then 3 at most
const int POINTS_PER_TILE = 10;
const int POINTS_BATTERY = 100;
const int BONUS_PER_MOVE = 10;          // victory bonus for each move left
const int START_TRIES = 500;            // attempts to build a start board with no circuit

// ---------- Levels ----------
const int LEVELS = 3;
const char LEVEL_NAME[LEVELS][20] = { "First Spark", "Twin Cells", "Power Grid" };
const int LEVEL_MOVES[LEVELS] = { 25, 22, 20 };
const int LEVEL_TARGET[LEVELS] = { 400, 1000, 1800 };
const int LEVEL_HINTS[LEVELS] = { 3, 3, 2 };
const char LEVEL_LAYOUT[LEVELS][ROWS][COLS + 1] = {
	{ "????????", "????????", "????????", "S??????B", "????????", "????????", "????????", "????????" },
	{ "???????B", "????????", "????????", "????????", "S???????", "????????", "????????", "???????B" },
	{ "B??????B", "????????", "????????", "???S????", "????????", "????????", "????????", "???B????" }
};

// ---------- High scores ----------
const int MAX_SCORES = 5;
const int NAME_SIZE = 21;               // 20 characters + '\0'

// ---------- Text input ----------
const int LINE_SIZE = 200;
const int MAX_TOKENS = 6;
const int TOKEN_SIZE = 20;

// ---------- Test boards (for testing only) ----------
const int DEV_TEST = 0;
const char TEST_BOARD[4][ROWS][2 * COLS + 1] = {
	{ // V1
		"I0I2I2L1T0T1L3X2",
		"T3L2I0L3L3L1T1L1",
		"I1L1I2T1L3X2T2L3",
		"S0I1I1I0I1I1I1B0",
		"L1L1T2X3L2X3L1L2",
		"T0L0I0I0L1T0X1L1",
		"I0L0I2L1L0I0I0I0",
		"L2I1X1T0L0L1I0L0" },
		{ // V2
			"I0I2I2L1T0T1L3X2",
			"T3L2I0L3L3L1T1L1",
			"I1L1I2I1L3X2T2L3",
			"S0I1I1I0I1I1I1B0",
			"L1L1T2X3L2X3L1L2",
			"T0L0I0I0L1T0X1L1",
			"I0L0I2L1L0I0I0I0",
			"L2I1X1T0L0L1I0L0" },
			{ // V3
				"L3T3L3L3I1L3B0L1",
				"I3X3T1X3L1I2I0X3",
				"I3X3L0I1L3I1I0L3",
				"S0I1I1I0I1I1T2T3",
				"I3T1T3L0L1T2I0X1",
				"I1L0T3L2T0I1I0I0",
				"I1L2L1T0I2I3I0X1",
				"T1T1I0T3L2I0B0L1" },
				{ // V4
					"T0L3T0I3L2T1I3B0",
					"L2I3I2L3L2L1T2T2",
					"I3X1L3I0L1I2T2X1",
					"L3L3I2L1I3L0I3L0",
					"S0I1L1T1I0L1I2L3",
					"L1T2I0I2L2I1X1L2",
					"L3I1L3L2L0L3L1L3",
					"T1X2T3T3I1L3L1L2" }
};
// FUNCTION PROTOTYPES

// Input
void copyText(char dst[], const char src[]);
bool sameText(const char a[], const char b[]);
bool readLine(char line[]);
void trimSpaces(char text[]);
int splitTokens(const char line[], char words[][TOKEN_SIZE]);
void toUpperText(char text[]);
bool parseInt(const char text[], int& value);
bool isValidName(const char name[]);
bool readPlayerName(char name[]);
int readMenuChoice(int low, int high);
int parseDirection(const char words[]);

// Board and network
bool isInside(int r, int c);
bool opensToward(int type, int rot, int dir);
bool isConnected(const int type[][COLS], const int rot[][COLS], int r, int c, int dir);
void randomTile(char& cell, int& type, int& rot);
void copyBoard(const int srcType[][COLS], const int srcRot[][COLS], int dstType[][COLS], int dstRot[][COLS]);
void startLevel(int level_number, char arr[][COLS], int type[][COLS], int rot[][COLS], int& moves_left, int& hints_left, int& score);
int findNetwork(const int type[][COLS], const int rot[][COLS], bool powered[][COLS], int& powered_batteries);

// Moves, scoring and hints
bool checkRotate(const int type[][COLS], int r, int c, char message[]);
bool checkSwap(const int type[][COLS], const int rot[][COLS], int r, int c, int d, char message[]);
void doRotate(int rot[][COLS], int r, int c);
void doSwap(char arr[][COLS], int type[][COLS], int rot[][COLS], int r, int c, int d);
int resolveCascades(char arr[][COLS], int type[][COLS], int rot[][COLS], int& score, int& best_stage);
bool findHint(const int type[][COLS], const int rot[][COLS], char message[]);

//Screens, high scores and the game
void printBoardArm(const char arr[][COLS], const int rot[][COLS], const bool powered[][COLS], int r, int c, int d, char symbol);
void displayBoard(const char arr[][COLS], const int rot[][COLS], const bool powered[][COLS]);
void displayScreen(int level_number, const char name[], int moves_left, int score, int hints_left,
	const char arr[][COLS], const int rot[][COLS], const bool powered[][COLS]);
void showHelp();
void showHowToPlay();
bool addHighScore(char high_names[][NAME_SIZE], int high_scores[], int high_levels[], int& high_count,
	const char name[], int score, int level_number);
void showHighScores(const char high_names[][NAME_SIZE], const int high_scores[], const int high_levels[], int high_count);
bool loadHighScores(char high_names[][NAME_SIZE], int high_scores[], int high_levels[], int& high_count);
void saveHighScores(const char high_names[][NAME_SIZE], const int high_scores[], const int high_levels[], int high_count);
int playLevel(int level_number, const char name[], int& finalScore);

// main function

int main() {
	srand((unsigned)time(0));

	char name[NAME_SIZE];
	char high_names[MAX_SCORES][NAME_SIZE];
	int high_scores[MAX_SCORES];
	int high_levels[MAX_SCORES];
	int high_count = 0;

	if (!loadHighScores(high_names, high_scores, high_levels, high_count)) {
		cout << "Warning: highscores.txt is damaged. Starting with an empty high-score table." << endl;
	}

	cout << " =============================================================" << endl;
	cout << "               \033[33m C I R C U I T  C A S C A D E\033[0m" << endl;
	cout << "    Connenct the source to the batteries. Trigger cascades." << endl;
	cout << " =============================================================" << endl;

	if (!readPlayerName(name))
		return 0;
	int choice_number = -1;
	while (choice_number != 0) {
		cout << " Main Menu : " << endl;
		cout << "  1  Play a level\n  2  How to play\n  3  High scores\n  0  Exit" << endl;
		choice_number = readMenuChoice(0, 3);
		if (choice_number == 1) {
			cout << " CHOOSE A LEVEL : " << endl;
			cout << "  1 First Spark    move 25    target 400    hints 3\n  2 Twins cell    moves 22    target 1000    hints 3;" << endl;
			cout << "  3 Power grid    moves 20    target 1800    hints 2\n  0 Back" << endl;
			int level_number = readMenuChoice(0, 3);
			if (level_number > 0) {
				int finalScore = 0;
				if (playLevel(level_number, name, finalScore) == 1) {
					if (addHighScore(high_names, high_scores, high_levels, high_count, name, finalScore, level_number)) {
						saveHighScores(high_names, high_scores, high_levels, high_count);
						cout << "\n Your score is in the high score table." << endl;
					}
				}
			}
		}
		else if (choice_number == 2)
			showHowToPlay();
		else if (choice_number == 3)
			showHighScores(high_names, high_scores, high_levels, high_count);
	}
	return 0;
}

// Manual copy of text 
void copyText(char dst[], const char src[]) {
	int i = 0;
	while (src[i] != '\0') {
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
}
// Manual equality check of two char arrays
bool sameText(const char a[], const char b[]) {
	int i = 0;
	while (a[i] != '\0' && b[i] != '\0') {
		if (a[i] != b[i]) {
			return false;
		}
		i++;
	}
	return a[i] == b[i];
}

// Reads a line from cin; returns false on end of input.
bool readLine(char line[]) {
	if (!cin.getline(line, LINE_SIZE)) {
		return false;
	}
	return true;
}

// Removes spaces at both ends of text.
void trimSpaces(char text[]) {
	int start = 0;
	while (text[start] == ' ') {
		start++;
	}
	int end = (int)strlen(text) - 1;
	while (end >= start && text[end] == ' ') {
		end--;
	}
	int j = 0;
	for (int i = start; i <= end; i++) {
		text[j] = text[i];
		j++;
	}
	text[j] = '\0';
}
// Splits line into words at spaces 
int splitTokens(const char line[], char words[][TOKEN_SIZE]) {
	int w_count = 0;
	int i = 0;
	while (line[i] != '\0' && w_count < MAX_TOKENS) {
		while (line[i] == ' ') {
			i++;
		}
		if (line[i] == '\0') {
			break;
		}
		int j = 0;
		while (line[i] != ' ' && line[i] != '\0') {
			if (j < TOKEN_SIZE - 1) {
				words[w_count][j] = line[i];
				j++;
			}
			i++;
		}
		words[w_count][j] = '\0';
		w_count++;
	}
	return w_count;
}

// Converts lowercase letters to uppercase 
void toUpperText(char text[]) {
	for (int i = 0; text[i] != '\0'; i++) {
		if (text[i] >= 'a' && text[i] <= 'z') {
			text[i] = (char)(text[i] - 32);
		}
	}
}
// Parses digits into value 
bool parseInt(const char text[], int& value) {
	int index = 0;
	value = 0;
	bool has_digit = false;
	while (text[index] == ' ') {
		index++;
	}
	while (text[index] >= '0' && text[index] <= '9') {
		value = value * 10 + (text[index] - '0');
		has_digit = true;
		index++;
	}
	while (text[index] == ' ') {
		index++;
	}
	if (has_digit == false || text[index] != '\0') {
		return false;
	}
	return true;
}

// Checks name rules 
bool isValidName(const char name[]) {
	int len = (int)strlen(name);
	if (len < 1 || len > 20) {
		return false;
	}
	bool isalpha = false;
	bool ischaracter = false;
	for (int i = 0; i < len; i++) {
		if (name[i] >= 65 && name[i] <= 90) {
			isalpha = true;
		}
		else if (name[i] >= 97 && name[i] <= 122) {
			isalpha = true;
		}
		else if (name[i] >= 48 && name[i] <= 57) {
			continue;
		}
		else if (name[i] == 32) {
			continue;
		}
		else {
			ischaracter = true;
		}
	}
	return (isalpha && !ischaracter);
}

// Reads and validates player name 
bool readPlayerName(char name[]) {
	cout << " Enter your name : ";
	if (!cin.getline(name, NAME_SIZE)) {
		return false;
	}
	trimSpaces(name);
	while (!isValidName(name)) {
		cout << " Invalid name. Use 1 to 20 letters,digits or spaces, with atleast one letter." << endl;
		cout << " Enter the name again : ";
		if (!cin.getline(name, NAME_SIZE)) {
			return false;
		}
		trimSpaces(name);
	}
	cout << " Welcome , " << name << " !" << endl;
	return true;
}

// Reads a menu choice between low and high 
int readMenuChoice(int low, int high) {
	char choice[500];
	bool is_valid_choice = false;
	int choice_number = 0;
	while (is_valid_choice == false) {
		cout << " Choice: ";
		if (!cin.getline(choice, 500)) {
			return 0;
		}
		if (!parseInt(choice, choice_number)) {
			cout << "   Please type a number." << endl;
		}
		else if (choice_number < low || choice_number > high) {
			cout << "   Please enter a choice only a number from " << low << " to " << high << "." << endl;
		}
		else {
			is_valid_choice = true;
		}
	}
	return choice_number;
}

// Converts direction word to 0..3 or -1 if invalid 
int parseDirection(const char words[]) {
	if (sameText(words, "U") || sameText(words, "UP"))
		return 0;
	if (sameText(words, "R") || sameText(words, "RIGHT"))
		return 1;
	if (sameText(words, "D") || sameText(words, "DOWN"))
		return 2;
	if (sameText(words, "L") || sameText(words, "LEFT"))
		return 3;
	return -1;
}


// Is cell (r, c) on the board?
bool isInside(int r, int c) {
	return (r >= 0 && r < ROWS && c >= 0 && c < COLS);
}

// Is the tile open toward dir?
bool opensToward(int type, int rot, int dir) {
	return BASE_OPEN[type][(dir - rot + 4) % 4];
}

// Are cell (r, c) and its neighbour both open towards each other
bool isConnected(const int type[][COLS], const int rot[][COLS], int r, int c, int dir) {
	int nr = r + ROW_STEP[dir];
	int nc = c + COL_STEP[dir];
	if (!isInside(nr, nc)) {
		return false;
	}
	int opposite = (dir + 2) % 4;
	bool current_open = opensToward(type[r][c], rot[r][c], dir);
	bool neighbour_open = opensToward(type[nr][nc], rot[nr][nc], opposite);
	return (current_open && neighbour_open);
}

// Picks a random tile char, type, and rotation (exact Phase 2 weights).
void randomTile(char& cell, int& type, int& rot) {
	int pick = rand() % 100;
	if (pick < 30) {
		cell = 'I';
		type = 0;
	}
	else if (pick < 65) {
		cell = 'L';
		type = 1;
	}
	else if (pick < 90) {
		cell = 'T';
		type = 2;
	}
	else {
		cell = 'X';
		type = 3;
	}
	if (cell == 'X') {
		rot = 0;
	}
	else {
		rot = rand() % 4;
	}
}

// Copies type and rot arrays into temporary arrays.
void copyBoard(const int srcType[][COLS], const int srcRot[][COLS], int dstType[][COLS], int dstRot[][COLS]) {
	for (int i = 0; i < ROWS; i++) {
		for (int j = 0; j < COLS; j++) {
			dstType[i][j] = srcType[i][j];
			dstRot[i][j] = srcRot[i][j];
		}
	}
}

// Sets up the level moves, hints, score, layout, and random board with no circuit.
void startLevel(int level_number, char arr[][COLS], int type[][COLS], int rot[][COLS], int& moves_left, int& hints_left, int& score) {
	moves_left = 0;
	hints_left = 0;
	score = 0;

	for (int i = 0; i < ROWS; i++) {
		for (int j = 0; j < COLS; j++) {
			arr[i][j] = ' ';
			type[i][j] = 0;
			rot[i][j] = 0;
		}
	}

	if (level_number == 1) {
		moves_left = 25;
		score = 0;
		hints_left = 3;
		arr[3][0] = 'S';
		arr[3][7] = 'B';
	}
	else if (level_number == 2) {
		moves_left = 22;
		score = 0;
		hints_left = 3;
		arr[4][0] = 'S';
		arr[0][7] = 'B';
		arr[7][7] = 'B';
	}
	else if (level_number == 3) {
		moves_left = 20;
		score = 0;
		hints_left = 2;
		arr[3][3] = 'S';
		arr[0][0] = 'B';
		arr[0][7] = 'B';
		arr[7][3] = 'B';
	}

	if (DEV_TEST >= 1 && DEV_TEST <= 4) {
		for (int i = 0; i < ROWS; i++) {
			for (int j = 0; j < COLS; j++) {
				arr[i][j] = TEST_BOARD[DEV_TEST - 1][i][2 * j];
				rot[i][j] = TEST_BOARD[DEV_TEST - 1][i][2 * j + 1] - '0';
				if (arr[i][j] == 'I')
					type[i][j] = 0;
				else if (arr[i][j] == 'L')
					type[i][j] = 1;
				else if (arr[i][j] == 'T')
					type[i][j] = 2;
				else if (arr[i][j] == 'X')
					type[i][j] = 3;
				else if (arr[i][j] == 'S')
					type[i][j] = 4;
				else if (arr[i][j] == 'B')
					type[i][j] = 5;
			}
		}
		return;
	}

	int tries = 0;
	int powered_batteries = 1;
	bool powered[ROWS][COLS];
	while (tries <= START_TRIES && powered_batteries > 0) {
		for (int i = 0; i < ROWS; i++) {
			for (int j = 0; j < COLS; j++) {
				if (arr[i][j] != 'S' && arr[i][j] != 'B') {
					randomTile(arr[i][j], type[i][j], rot[i][j]);
				}
				else if (arr[i][j] == 'S') {
					type[i][j] = 4;
					rot[i][j] = 0;
				}
				else if (arr[i][j] == 'B') {
					type[i][j] = 5;
					rot[i][j] = 0;
				}
			}
		}
		findNetwork(type, rot, powered, powered_batteries);
		tries++;
	}
}

// Finds all powered cells from S 
int findNetwork(const int type[][COLS], const int rot[][COLS], bool powered[][COLS], int& powered_batteries) {
	int source_row = -1, source_col = -1;
	for (int r = 0; r < 8; r++) {
		for (int c = 0; c < 8; c++) {
			powered[r][c] = false;
			if (type[r][c] == 4) {
				source_row = r;
				source_col = c;
				powered[source_row][source_col] = true;
			}
		}
	}

	int queue[CELLS][2];
	int head = 0, tail = 0;
	if (source_row != -1) {
		queue[tail][0] = source_row;
		queue[tail][1] = source_col;
		tail++;
	}

	while (head < tail) {
		int r = queue[head][0];
		int c = queue[head][1];
		head++;
		for (int d = 0; d < 4; d++) {
			int nr = r + ROW_STEP[d];
			int nc = c + COL_STEP[d];
			if (isInside(nr, nc) && isConnected(type, rot, r, c, d) && powered[nr][nc] == false) {
				powered[nr][nc] = true;
				queue[tail][0] = nr;
				queue[tail][1] = nc;
				tail++;
			}
		}
	}

	int powered_wires = 0;
	powered_batteries = 0;
	for (int r = 0; r < ROWS; r++) {
		for (int c = 0; c < COLS; c++) {
			if (powered[r][c] == true) {
				if (type[r][c] == 5) {
					powered_batteries++;
				}
				else if (type[r][c] != 4 && type[r][c] != 5) {
					powered_wires++;
				}
			}
		}
	}
	return powered_wires;
}

// Checks rotate rules 
bool checkRotate(const int type[][COLS], int r, int c, char message[]) {
	if (!isInside(r, c)) {
		copyText(message, "  \033[31mRow and column must be 1 to 8.\033[0m");
		return false;
	}
	if (type[r][c] == 4 || type[r][c] == 5) {
		copyText(message, "  \033[31mFixed tiles cannot be rotated.\033[0m");
		return false;
	}
	if (type[r][c] == 3) {
		copyText(message, "  \033[31mCross tiles look the same in every direction.\033[0m");
		return false;
	}
	return true;
}

// Checks swap rules 
bool checkSwap(const int type[][COLS], const int rot[][COLS], int r, int c, int d, char message[]) {
	int nr = r + ROW_STEP[d];
	int nc = c + COL_STEP[d];
	if (!isInside(r, c) || !isInside(nr, nc)) {
		copyText(message, "  \033[31mBoth tiles must be on the board.\033[0m");
		return false;
	}
	if (type[r][c] >= 4 || type[nr][nc] >= 4) {
		copyText(message, "  \033[31mFixed tiles cannot be swapped.\033[0m");
		return false;
	}
	if (type[r][c] == type[nr][nc] && rot[r][c] == rot[nr][nc]) {
		copyText(message, "  \033[31mTiles are identical.\033[0m");
		return false;
	}
	return true;
}

// Rotates a tile clockwise.
void doRotate(int rot[][COLS], int r, int c) {
	rot[r][c] = (rot[r][c] + 1) % 4;
}

// Swaps two tiles 
void doSwap(char arr[][COLS], int type[][COLS], int rot[][COLS], int r, int c, int d) {
	int nr = r + ROW_STEP[d];
	int nc = c + COL_STEP[d];
	char tempType = arr[r][c];
	arr[r][c] = arr[nr][nc];
	arr[nr][nc] = tempType;
	int tempRot = rot[r][c];
	rot[r][c] = rot[nr][nc];
	rot[nr][nc] = tempRot;
	int temp = type[r][c];
	type[r][c] = type[nr][nc];
	type[nr][nc] = temp;
}

// Runs the cascade stage loop after an accepted move 
int resolveCascades(char arr[][COLS], int type[][COLS], int rot[][COLS], int& score, int& best_stage) {
	int stage = 0;
	int points = 0;
	bool powered[ROWS][COLS];
	int powered_batteries = 0;
	int powered_wires = findNetwork(type, rot, powered, powered_batteries);

	while (powered_batteries > 0 && stage < MAX_STAGES) {
		stage++;
		int multiplier = stage;
		if (stage >= MAX_MULTIPLIER) {
			multiplier = MAX_MULTIPLIER;
		}
		points = powered_wires * POINTS_PER_TILE * multiplier + powered_batteries * POINTS_BATTERY;
		score += points;
		if (points > best_stage) {
			best_stage = points;
		}
		if (stage == 1) {
			cout << "\n \033[32mCircuit ! Stage " << stage << ": " << powered_wires << " tiles x 10 x " << multiplier << " + " << powered_batteries << " battery x 100 = " << points << " points.\033[0m" << endl;
		}
		else if (stage >= 2) {
			cout << "\n \033[31mCascade ! Stage " << stage << ": " << powered_wires << " tiles x 10 x " << multiplier << " + " << powered_batteries << " battery x 100 = " << points << " points.\033[0m" << endl;
		}
		for (int i = 0; i < ROWS; i++) {
			for (int j = 0; j < COLS; j++) {
				if (powered[i][j] == true && arr[i][j] != 'S' && arr[i][j] != 'B') {
					randomTile(arr[i][j], type[i][j], rot[i][j]);
				}
			}
		}
		powered_wires = findNetwork(type, rot, powered, powered_batteries);
	}
	return stage;
}

// Searches a copy of the board for the best hint 
bool findHint(const int type[][COLS], const int rot[][COLS], char message[]) {
	bool powered[ROWS][COLS];
	int temp_type[ROWS][COLS];
	int temp_rot[ROWS][COLS];
	bool temp_powered[ROWS][COLS];

	int powered_batteries = 0;
	int powered_wires = findNetwork(type, rot, powered, powered_batteries);
	int current_wires = powered_wires;
	int best_wires = current_wires;
	int best_row = -1;
	int best_col = -1;
	int best_action = -1;
	bool found_circuit = false;

	for (int r = 0; r < ROWS; r++) {
		for (int c = 0; c < COLS; c++) {
			// Try rotate
			if (found_circuit == false && type[r][c] != 4 && type[r][c] != 5 && type[r][c] != 3) {
				copyBoard(type, rot, temp_type, temp_rot);
				temp_rot[r][c] = (temp_rot[r][c] + 1) % 4;
				int temp_powered_batteries = 0;
				int temp_powered_wires = findNetwork(temp_type, temp_rot, temp_powered, temp_powered_batteries);
				int new_wires = temp_powered_wires;
				int new_batteries = temp_powered_batteries;
				if (new_batteries > 0) {
					best_row = r;
					best_col = c;
					best_action = 0;
					found_circuit = true;
				}
				else if (new_wires > best_wires) {
					best_wires = new_wires;
					best_row = r;
					best_col = c;
					best_action = 0;
				}
			}
			// Try swap right
			if (found_circuit == false && c + 1 < 8 && type[r][c] != 4 && type[r][c] != 5 &&
				type[r][c + 1] != 4 && type[r][c + 1] != 5 &&
				!(type[r][c] == type[r][c + 1] && rot[r][c] == rot[r][c + 1])) {
				copyBoard(type, rot, temp_type, temp_rot);
				int swapRot = temp_rot[r][c];
				temp_rot[r][c] = temp_rot[r][c + 1];
				temp_rot[r][c + 1] = swapRot;
				int swapType = temp_type[r][c];
				temp_type[r][c] = temp_type[r][c + 1];
				temp_type[r][c + 1] = swapType;
				int temp_powered_batteries = 0;
				int temp_powered_wires = findNetwork(temp_type, temp_rot, temp_powered, temp_powered_batteries);
				int new_wires = temp_powered_wires;
				int new_batteries = temp_powered_batteries;
				if (new_batteries > 0) {
					best_row = r;
					best_col = c;
					best_action = 1;
					found_circuit = true;
				}
				else if (new_wires > best_wires) {
					best_wires = new_wires;
					best_row = r;
					best_col = c;
					best_action = 1;
				}
			}
			// Try swap down
			if (found_circuit == false && r + 1 < 8 && type[r][c] != 4 && type[r][c] != 5 &&
				type[r + 1][c] != 4 && type[r + 1][c] != 5 &&
				!(type[r][c] == type[r + 1][c] && rot[r][c] == rot[r + 1][c])) {
				copyBoard(type, rot, temp_type, temp_rot);
				int swapRot = temp_rot[r][c];
				temp_rot[r][c] = temp_rot[r + 1][c];
				temp_rot[r + 1][c] = swapRot;
				int swapType = temp_type[r][c];
				temp_type[r][c] = temp_type[r + 1][c];
				temp_type[r + 1][c] = swapType;
				int temp_powered_batteries = 0;
				int temp_powered_wires = findNetwork(temp_type, temp_rot, temp_powered, temp_powered_batteries);
				int new_wires = temp_powered_wires;
				int new_batteries = temp_powered_batteries;
				if (new_batteries > 0) {
					best_row = r;
					best_col = c;
					best_action = 2;
					found_circuit = true;
				}
				else if (new_wires > best_wires) {
					best_wires = new_wires;
					best_row = r;
					best_col = c;
					best_action = 2;
				}
			}
		}
	}

	if (best_action == -1) {
		cout << " \033[31m No single move helps to grow or complete a circuit.\033[0m" << endl;
		copyText(message, "");
		return false;
	}
	cout << " \033[32m Hint: \033[0m";
	if (best_action == 0) {
		cout << "\033[32mR " << best_row + 1 << " " << best_col + 1 << "\033[0m";
	}
	else if (best_action == 1) {
		cout << "\033[32mS " << best_row + 1 << " " << best_col + 1 << " R\033[0m";
	}
	else if (best_action == 2) {
		cout << "\033[32mS " << best_row + 1 << " " << best_col + 1 << " D\033[0m";
	}
	if (found_circuit == true) {
		cout << " \033[32m completes a circuit.\033[0m" << endl;
	}
	else {
		cout << "  \033[32mgrows the powered network to " << best_wires << " tiles.\033[0m" << endl;
	}
	copyText(message, "");
	return true;
}

// Prints the 8x8 board 
void printBoardArm(const char arr[][COLS], const int rot[][COLS], const bool powered[][COLS], int r, int c, int d, char symbol) {
	int current_type = 0;
	for (int k = 0; k < TILE_TYPES; k++) {
		if (arr[r][c] == TILE_CODE[k])
			current_type = k;
	}
	bool open = opensToward(current_type, rot[r][c], d);
	if (open == false) {
		cout << " ";
		return;
	}
	int nr = r + ROW_STEP[d];
	int nc = c + COL_STEP[d];
	bool connected = false;
	if (isInside(nr, nc)) {
		int neighbour_type = 0;
		for (int k = 0; k < TILE_TYPES; k++) {
			if (arr[nr][nc] == TILE_CODE[k])
				neighbour_type = k;
		}
		int opposite = (d + 2) % 4;
		bool neighbour_open = opensToward(neighbour_type, rot[nr][nc], opposite);
		if (neighbour_open == true)
			connected = true;
	}
	if (powered[r][c] == true && connected == true)
		cout << "\033[33m" << symbol << "\033[0m";
	else if (powered[r][c] == true)
		cout << "\033[31m" << symbol << "\033[0m";
	else if (connected == true)
		cout << "\033[37m" << symbol << "\033[0m";
	else
		cout << "\033[90m" << symbol << "\033[0m";
}

void displayBoard(const char arr[][COLS], const int rot[][COLS], const bool powered[][COLS]) {
	cout << "        ";
	for (int i = 0; i < 8; i++) {
		cout << "\033[36m" << i + 1 << "    \033[0m";
	}
	cout << endl;
	for (int i = 0; i < 8; i++) {
		cout << "      ";
	}
	cout << endl;
	for (int i = 0; i < 8; i++) {
		cout << "      ";
		for (int j = 0; j < 8; j++) {
			cout << "  ";
			printBoardArm(arr, rot, powered, i, j, UP, '|');
			cout << "  ";
		}
		cout << endl;
		cout << "\033[36m  " << i + 1 << "\033[0m   ";
		for (int j = 0; j < 8; j++) {
			printBoardArm(arr, rot, powered, i, j, LEFT, '-');
			printBoardArm(arr, rot, powered, i, j, LEFT, '-');
			if (arr[i][j] == 'S')
				cout << "\033[45mS\033[0m";
			else if (arr[i][j] == 'B')
				cout << (powered[i][j] ? "\033[42mB\033[0m" : "\033[44mB\033[0m");
			else if (powered[i][j] == true)
				cout << "\033[33m*\033[0m";
			else
				cout << "+";
			printBoardArm(arr, rot, powered, i, j, RIGHT, '-');
			printBoardArm(arr, rot, powered, i, j, RIGHT, '-');
		}
		cout << " \033[36m  " << i + 1 << "\033[0m" << endl;
		cout << "      ";
		for (int j = 0; j < 8; j++) {
			cout << "  ";
			printBoardArm(arr, rot, powered, i, j, DOWN, '|');
			cout << "  ";
		}
		cout << endl;
	}
	for (int i = 0; i < 8; i++) {
		cout << "      ";
	}
	cout << endl;
	cout << "        ";
	for (int i = 0; i < 8; i++) {
		cout << "\033[36m" << i + 1 << "  \033[0m  ";
	}
	cout << endl;
}

// Prints the header, board, and prompt line
void displayScreen(int level_number, const char name[], int moves_left, int score, int hints_left,
	const char arr[][COLS], const int rot[][COLS], const bool powered[][COLS]) {
	cout << "\n =======================================================" << endl;
	cout << "   LEVEL " << level_number << ": " << LEVEL_NAME[level_number - 1] << "         Player: " << name << endl;
	cout << "   Moves Left: " << moves_left << "/" << LEVEL_MOVES[level_number - 1] << "    \033[33m Score: " << score << "/" << LEVEL_TARGET[level_number - 1] << "\033[0m     Hints: " << hints_left << endl;
	cout << " =======================================================" << endl;
	displayBoard(arr, rot, powered);
	cout << "\n  OK.Build a path from source to battery." << endl;
	cout << "\n  Commands: R row col | S row col U/D/L/R | H = hint | HELP | Q = quit " << endl;
}

// Prints the short HELP list 
void showHelp() {
	cout << "  Commands:| R row col | S row col U/D/L/R | H | HELP | Q\n" << endl;
}

// Prints the How To Play screen 
void showHowToPlay() {
	cout << " The board is an 8 x 8 grid of wire tiles.Energy leaves the source S and\n" << endl;
	cout << " flows along wires.Two tiles connect only when both have an arm on the shared side." << endl;
	cout << " Rotate or swap tiles to build a path from S to a battery B. " << endl << endl;
	cout << " When a battery is powered you complete a CIRCUIT :" << endl;
	cout << " -every powered wire tile is removed and replaced by a new random tile;" << endl;
	cout << " -points = tiles x 10 x stage multiplier + 100 for each powered battery;" << endl;
	cout << " -if the new tiles form another circuit, it is a CASCADE : the next stage" << endl;
	cout << " scores again with a bigger multiplier(x2, then x3 at most), up to 10 stages." << endl << endl;
	cout << " Each rotate or swap uses one move.Hints and help are free." << endl;
	cout << " Reach the target score before your moves run out to win the level." << endl;
	cout << " Moves you have left give a bonus of 10 points each." << endl << endl << endl;
	cout << " COMMANDS(capital or small letters both work)" << endl;
	cout << " R row col          Rotate a tile a quarter turn clockwise.Example: R 4 2" << endl;
	cout << " S row col dir      Swap a tile with its neighbour U, D, L or R.Example : S 4 2 R" << endl;
	cout << " H                  Hint : suggests a good move(limited, does not use a move)" << endl;
	cout << " HELP               Show this list" << endl;
	cout << " Q                  Quit the level(asks to confirm)" << endl << endl;
	cout << " SYMBOLS" << endl;
	cout << " S = source(energy starts here)     B = battery(connect it to score)" << endl;
	cout << "| and -= straight wire + = corner, T - junction or cross   * = powered wire" << endl;
	cout << " Yellow = powered.White = connected, no power.Red arm = powered but leads nowhere." << endl;
	cout << " Two tiles connect only when BOTH have an arm on the side they share." << endl;
}

// Inserts a score in descending order
bool addHighScore(char high_names[][NAME_SIZE], int high_scores[], int high_levels[], int& high_count,
	const char name[], int score, int level_number) {
	int pos = 0;
	while (pos < high_count && high_scores[pos] >= score) {
		pos++;
	}
	if (pos >= MAX_SCORES) {
		return false;
	}
	if (high_count < MAX_SCORES) {
		high_count++;
	}
	for (int i = high_count - 1; i > pos; i--) {
		copyText(high_names[i], high_names[i - 1]);
		high_scores[i] = high_scores[i - 1];
		high_levels[i] = high_levels[i - 1];
	}
	copyText(high_names[pos], name);
	high_scores[pos] = score;
	high_levels[pos] = level_number;
	return true;
}

// Prints the high-score table 
void showHighScores(const char high_names[][NAME_SIZE], const int high_scores[], const int high_levels[], int high_count) {
	if (high_count == 0) {
		cout << " No Level completed yet" << endl;
	}
	else {
		cout << "\nHIGH SCORES" << endl;
		cout << setw(15) << " Rank" << setw(15) << " Name" << setw(10) << " Scores" << setw(10) << " Level" << endl << endl;
		for (int i = 0; i < high_count; i++) {
			cout << setw(15) << i + 1 << setw(15) << high_names[i] << setw(10) << high_scores[i] << setw(10) << high_levels[i] << endl;
		}
	}
}

// Loads highscores.txt all-or-nothing. Missing file returns true with empty table.
bool loadHighScores(char high_names[][NAME_SIZE], int high_scores[], int high_levels[], int& high_count) {
	high_count = 0;
	ifstream in("highscores.txt");
	if (!in) {
		return true;
	}
	int fileCount = 0;
	if (!(in >> fileCount) || fileCount < 0 || fileCount > MAX_SCORES) {
		return false;
	}
	in.ignore(1000, '\n');

	char tempNames[MAX_SCORES][NAME_SIZE];
	int tempScores[MAX_SCORES];
	int tempLevels[MAX_SCORES];

	for (int i = 0; i < fileCount; i++) {
		if (!in.getline(tempNames[i], NAME_SIZE)) {
			return false;
		}
		trimSpaces(tempNames[i]);
		if (!isValidName(tempNames[i])) {
			return false;
		}
		if (!(in >> tempScores[i] >> tempLevels[i])) {
			return false;
		}
		if (tempScores[i] < 0 || tempLevels[i] < 1 || tempLevels[i] > LEVELS) {
			return false;
		}
		in.ignore(1000, '\n');
	}

	for (int i = 0; i < fileCount; i++) {
		addHighScore(high_names, high_scores, high_levels, high_count, tempNames[i], tempScores[i], tempLevels[i]);
	}
	return true;
}

// Saves the high-score table to highscores.txt.
void saveHighScores(const char high_names[][NAME_SIZE], const int high_scores[], const int high_levels[], int high_count) {
	ofstream out("highscores.txt");
	if (!out) {
		return;
	}
	out << high_count << "\n";
	for (int i = 0; i < high_count; i++) {
		out << high_names[i] << "\n" << high_scores[i] << " " << high_levels[i] << "\n";
	}
}

// Plays one complete level
int playLevel(int level_number, const char name[], int& finalScore) {
	int moves_left = 0, hints_left = 0, score = 0;
	char arr[ROWS][COLS];
	int type[ROWS][COLS];
	int rot[ROWS][COLS];
	bool powered[ROWS][COLS];

	startLevel(level_number, arr, type, rot, moves_left, hints_left, score);
	int cascades = 0;
	int best_stage = 0;

	char cmd[LINE_SIZE];
	char words[MAX_TOKENS][TOKEN_SIZE];
	char message[LINE_SIZE];

	while (moves_left > 0 && score < LEVEL_TARGET[level_number - 1]) {
		int powered_batteries = 0;
		findNetwork(type, rot, powered, powered_batteries);
		displayScreen(level_number, name, moves_left, score, hints_left, arr, rot, powered);

		cout << "  > ";
		if (!readLine(cmd)) {
			return -1;
		}
		int w_count = splitTokens(cmd, words);
		for (int i = 0; i < w_count; i++) {
			toUpperText(words[i]);
		}

		bool accepted_move = false;
		if (w_count == 0) {
			cout << "  Type a command. Help show a list.";
		}
		// 1. Rotate
		else if (sameText(words[0], "R") || sameText(words[0], "ROTATE")) {
			int r = 0, c = 0;
			if (w_count != 3 || !parseInt(words[1], r) || !parseInt(words[2], c)) {
				cout << " \033[31m Usage: R row col.  (Example: R 4 3) \033[0m";
			}
			else {
				r = r - 1;
				c = c - 1;
				if (!checkRotate(type, r, c, message)) {
					cout << message << endl;
				}
				else {
					doRotate(rot, r, c);
					moves_left--;
					accepted_move = true;
					cout << "  Rotated the tile at row " << ++r << " and at column " << ++c << ". ";
				}
			}
		}
		// 2. SWAP
		else if (sameText(words[0], "S") || sameText(words[0], "SWAP")) {
			int r = 0, c = 0, d = -1;
			if (w_count != 4 || !parseInt(words[1], r) || !parseInt(words[2], c)) {
				cout << " \033[31mUsage: S row col U/D/R/L.    (Eample: S 5 4 R)\033[0m";
			}
			else if ((d = parseDirection(words[3])) == -1) {
				cout << " \033[31mInvalid direction. Use U, D, L or R.\033[0m\n";
			}
			else {
				r = r - 1;
				c = c - 1;
				if (!checkSwap(type, rot, r, c, d, message)) {
					cout << message << endl;
				}
				else {
					doSwap(arr, type, rot, r, c, d);
					moves_left--;
					cout << "  Swapped the tile at row " << ++r << " and at column " << ++c << ". ";
					accepted_move = true;
				}
			}
		}
		// 3. HINT
		else if (sameText(words[0], "H") || sameText(words[0], "HINT")) {
			if (w_count != 1) {
				cout << "\033[31mUsage: H.\033[0m\n";
			}
			else if (hints_left == 0) {
				cout << " \033[31m No hints left.\033[0m\n" << endl;
			}
			else {
				hints_left--;
				findHint(type, rot, message);
			}
		}
		// 4. HELP
		else if (sameText(words[0], "HELP")) {
			if (w_count != 1) {
				cout << "\033[31mUsage: HELP.\033[0m\n";
			}
			else {
				showHelp();
			}
		}
		// 5. QUIT
		else if (sameText(words[0], "Q") || sameText(words[0], "QUIT")) {
			if (w_count != 1) {
				cout << "\033[31mUsage: Q.\033[0m\n";
			}
			else {
				char ans;
				cout << "  Quit this level? (Your high scores will not be saved) (Y/N): ";
				cin >> ans;
				cin.ignore(10000, '\n');
				if (ans == 'Y' || ans == 'y') {
					return -1;
				}
				else {
					cout << "Continue playing.\n";
				}
			}
		}
		else {
			cout << "\033[31mUnknown command. Type HELP for a list.\033[0m\n";
		}

		if (accepted_move == true) {
			int stage = resolveCascades(arr, type, rot, score, best_stage);
			if (stage == 0) {
				cout << " No Circuit yet" << endl;
			}
			if (stage >= 2) {
				cascades += 1;
			}
			if (score >= LEVEL_TARGET[level_number - 1]) {
				int original_score = score;
				int bonus = moves_left * BONUS_PER_MOVE;
				score += bonus;
				finalScore = score;
				cout << " \033[32 *** LEVEL COMPLETE ! ***\033[0m" << endl;
				cout << "  Score " << original_score << " + bonus " << bonus << " (" << moves_left << " moves_left x 10) = " << score << endl;
				cout << "  Moves used = " << LEVEL_MOVES[level_number - 1] - moves_left << "    Best stage: " << best_stage << " points " << "     Cascades = " << cascades << endl;
				return 1;
			}
			else if (moves_left == 0) {
				finalScore = score;
				cout << " \033[31m *** OUT OF MOVES ***\033[0m" << endl;
				cout << "  Final score : " << score << "   (Target was " << LEVEL_TARGET[level_number - 1] << ")" << endl;
				cout << "  Best stage: " << best_stage << "  points      Cascades: " << cascades << endl;
				return 0;
			}
		}
	}
	return 0;
}