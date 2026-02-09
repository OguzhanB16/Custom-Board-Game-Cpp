#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;


enum CellState { INVALID, EMPTY, USER1, USER2, COMPUTER };

class ConnectFour {
private:
 
    class Cell {
    private:
        char position; // Sütun (A, B, C...)
        int rowNumber; // Satýr (0, 1, 2...)
        CellState state;

    public:
       
        Cell() : position('A'), rowNumber(0), state(INVALID) {}
        Cell(char pos, int r, CellState s) : position(pos), rowNumber(r), state(s) {}

        // Getter & Setter
        void setPosition(char p) { position = p; }
        void setRow(int r) { rowNumber = r; }
        void setState(CellState s) { state = s; }
        char getPosition() const { return position; }
        int getRow() const { return rowNumber; }
        CellState getState() const { return state; }

        // Operator ==
        bool operator==(const Cell& other) const {
            return (this->position == other.position && 
                    this->rowNumber == other.rowNumber && 
                    this->state == other.state);
        }

        // Pre-increment ++ 
        Cell& operator++() {
            if (state == INVALID) return *this; 
            
            if (state == EMPTY) state = USER1;
            else if (state == USER1) state = USER2;
            else if (state == USER2) state = COMPUTER;
            else state = EMPTY;
            return *this;
        }

        // Post-increment ++
        Cell operator++(int) {
            Cell temp = *this;
            ++(*this);
            return temp;
        }

        // Stream Insertion (<<) Ekrana basma
        friend ostream& operator<<(ostream& os, const Cell& cell) {
            char c;
            if (cell.state == INVALID) c = ' '; 
            else if (cell.state == USER1) c = 'X';
            else if (cell.state == USER2) c = 'O';
            else if (cell.state == COMPUTER) c = 'C'; 
            else c = '.'; 
            os << c;
            return os;
        }

        // Stream Extraction (>>) Okuma
        friend istream& operator>>(istream& is, Cell& cell) {
            int temp;
            is >> temp;
            
            if(temp >= 0 && temp <= 4) cell.state = static_cast<CellState>(temp);
            return is;
        }
    };
    

    Cell** gameBoard; // 2D Dynamic Array
    int rows;
    int cols;
    bool isVsComputer;

    // Yardýmcý fonksiyonlar
    void allocateBoard(int r, int c);
    void deallocateBoard();
    int getColumnIndex(char c) const;
    bool checkLine(CellState s) const; 

public:
    // Constructors
    ConnectFour(); // 5x5 Varsayýlan
    ConnectFour(int r, int c); // Parametreli
    ConnectFour(string filename); // Dosyadan Þekil Okuma

    
    ~ConnectFour(); // Destructor
    ConnectFour(const ConnectFour& other); // Copy Constructor
    ConnectFour& operator=(const ConnectFour& other); // Assignment Operator

    // Oyun Fonksiyonlarý
    void printBoard() const;
    void saveGame(string filename) const;
    
    bool play(char cellPos); // User play
    bool play();             // Computer play
    int playGame();          
    bool gameEnded();        
    
    // Operatörler
    bool operator==(const ConnectFour& other) const; 
    bool operator!=(const ConnectFour& other) const; 

    int getRows() const { return rows; }
    int getCols() const { return cols; }
};



void ConnectFour::allocateBoard(int r, int c) {
    rows = r;
    cols = c;
    gameBoard = new Cell*[rows];
    for (int i = 0; i < rows; ++i) {
        gameBoard[i] = new Cell[cols];
        for (int j = 0; j < cols; ++j) {
            gameBoard[i][j].setPosition('A' + j);
            gameBoard[i][j].setRow(i);
          
            gameBoard[i][j].setState(INVALID); 
        }
    }
}

void ConnectFour::deallocateBoard() {
    if (gameBoard != NULL) { 
        for (int i = 0; i < rows; ++i) {
            delete[] gameBoard[i];
        }
        delete[] gameBoard;
        gameBoard = NULL;
    }
}

// 1. Constructor: Standart Kare Tahta
ConnectFour::ConnectFour() {
    allocateBoard(5, 5);
    // Standart oyunda her yer oynanabilir (EMPTY)
    for(int i=0; i<rows; ++i)
        for(int j=0; j<cols; ++j)
            gameBoard[i][j].setState(EMPTY);
            
    isVsComputer = true;
}

// 2. Constructor: N x N
ConnectFour::ConnectFour(int r, int c) {
    allocateBoard(r, c);
    // Standart oyunda her yer oynanabilir (EMPTY)
    for(int i=0; i<rows; ++i)
        for(int j=0; j<cols; ++j)
            gameBoard[i][j].setState(EMPTY);
            
    isVsComputer = true;
}

// 3. Constructor: Dosyadan Þekil Okuma
ConnectFour::ConnectFour(string filename) {
    ifstream file(filename.c_str()); 
    if (!file.is_open()) {
        cerr << "Dosya acilamadi! Varsayilan 5x5 olusturuluyor." << endl;
        allocateBoard(5, 5);
      
        for(int i=0; i<rows; ++i)
            for(int j=0; j<cols; ++j)
                gameBoard[i][j].setState(EMPTY);
        return;
    }

    string line;
    int maxCols = 0;
    int lineCount = 0;
    
    
    while (getline(file, line)) {
        if (static_cast<int>(line.length()) > maxCols) maxCols = line.length();
        lineCount++;
    }
    
    file.clear();
    file.seekg(0, ios::beg); 

    allocateBoard(lineCount, maxCols);

    for(int i=0; i<rows; ++i) {
        if(getline(file, line)) {
            for(int j=0; j<cols; ++j) {
                if (j < static_cast<int>(line.length())) {
                    
                    if(line[j] == '*') {
                        gameBoard[i][j].setState(EMPTY); 
                    } 
                
                }
            }
        }
    }
    file.close();
    isVsComputer = true;
}

ConnectFour::~ConnectFour() {
    deallocateBoard();
}

ConnectFour::ConnectFour(const ConnectFour& other) : gameBoard(NULL) {
    allocateBoard(other.rows, other.cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            gameBoard[i][j] = other.gameBoard[i][j];
        }
    }
    isVsComputer = other.isVsComputer;
}

ConnectFour& ConnectFour::operator=(const ConnectFour& other) {
    if (this == &other) return *this;
    deallocateBoard();
    allocateBoard(other.rows, other.cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            gameBoard[i][j] = other.gameBoard[i][j];
        }
    }
    isVsComputer = other.isVsComputer;
    return *this;
}

int ConnectFour::getColumnIndex(char c) const {
    if (c >= 'a' && c <= 'z') return c - 'a';
    if (c >= 'A' && c <= 'Z') return c - 'A';
    return -1;
}

void ConnectFour::printBoard() const {
    cout << "  ";
    for (int j = 0; j < cols; ++j) cout << (char)('A' + j) << " ";
    cout << endl;

    for (int i = 0; i < rows; ++i) {
        cout << i + 1 << " ";
        for (int j = 0; j < cols; ++j) {
            
            cout << gameBoard[i][j] << " "; 
        }
        cout << endl;
    }
}

void ConnectFour::saveGame(string filename) const {
    ofstream file(filename.c_str());
    if (file.is_open()) {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                
                if (gameBoard[i][j].getState() == INVALID) file << " ";
                else if (gameBoard[i][j].getState() == EMPTY) file << "*";
                else if (gameBoard[i][j].getState() == USER1) file << "X";
                else if (gameBoard[i][j].getState() == USER2) file << "O";
                else if (gameBoard[i][j].getState() == COMPUTER) file << "C";
            }
            file << endl;
        }
        file.close();
        cout << "Oyun durumu kaydedildi: " << filename << endl;
    } else {
        cerr << "Hata: Dosya yazilamadi!" << endl;
    }
}

bool ConnectFour::play(char cellPos) {
    int col = getColumnIndex(cellPos);
    if (col < 0 || col >= cols) {
        cerr << "Gecersiz sutun!" << endl;
        return false;
    }

 
    for (int i = rows - 1; i >= 0; --i) {
    
        if (gameBoard[i][col].getState() == EMPTY) {
            gameBoard[i][col].setState(USER1);
            return true;
        }
    }
    cerr << "Sutun dolu veya gecersiz!" << endl;
    return false;
}

bool ConnectFour::play() {
    int attempts = 0;
    while (attempts < 100) {
        int col = rand() % cols;
      
        for (int i = rows - 1; i >= 0; --i) {
            if (gameBoard[i][col].getState() == EMPTY) {
                gameBoard[i][col].setState(COMPUTER);
                cout << "Bilgisayar " << (char)('A' + col) << " sutununa oynadi." << endl;
                return true;
            }
        }
        attempts++;
    }
    return false;
}

bool ConnectFour::checkLine(CellState s) const {
    // Yatay
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols - 3; c++)
            if (gameBoard[r][c].getState() == s && gameBoard[r][c+1].getState() == s &&
                gameBoard[r][c+2].getState() == s && gameBoard[r][c+3].getState() == s) return true;

    // Dikey
    for (int r = 0; r < rows - 3; r++)
        for (int c = 0; c < cols; c++)
            if (gameBoard[r][c].getState() == s && gameBoard[r+1][c].getState() == s &&
                gameBoard[r+2][c].getState() == s && gameBoard[r+3][c].getState() == s) return true;

    // Çapraz
    for (int r = 0; r < rows - 3; r++)
        for (int c = 0; c < cols - 3; c++)
            if (gameBoard[r][c].getState() == s && gameBoard[r+1][c+1].getState() == s &&
                gameBoard[r+2][c+2].getState() == s && gameBoard[r+3][c+3].getState() == s) return true;
    
    for (int r = 0; r < rows - 3; r++)
        for (int c = 3; c < cols; c++)
            if (gameBoard[r][c].getState() == s && gameBoard[r+1][c-1].getState() == s &&
                gameBoard[r+2][c-2].getState() == s && gameBoard[r+3][c-3].getState() == s) return true;
    
    return false;
}

bool ConnectFour::gameEnded() {
    if (checkLine(USER1)) {
        cout << "Oyun Bitti! X Kazandi!" << endl;
        return true;
    }
    if (checkLine(COMPUTER)) { 
        cout << "Oyun Bitti! Bilgisayar Kazandi!" << endl;
        return true;
    }
    if (checkLine(USER2)) {
        cout << "Oyun Bitti! O Kazandi!" << endl;
        return true;
    }

    bool full = true;
    // Beraberlik kontrolü
    for(int i=0; i<rows; ++i)
        for(int j=0; j<cols; ++j)
            if(gameBoard[i][j].getState() == EMPTY) full = false;
    
    if(full) {
        cout << "Oyun Bitti! Berabere!" << endl;
        return true;
    }

    return false;
}

int ConnectFour::playGame() {
    string filename;
    cout << "Board dosya adi girin (yoksa 'default' yazin): ";
    cin >> filename;

    if (filename != "default") {
        ifstream checkFile(filename.c_str());
        if(checkFile.good()) {
             checkFile.close();
             deallocateBoard(); 
             ConnectFour temp(filename); 
             *this = temp; 
             cout << "Dosya basariyla yuklendi: " << filename << endl;
        } else {
            cout << "HATA: Dosya bulunamadi! Varsayilan tahta ile devam ediliyor." << endl;
        }
    }

    cout << "Oyun Basliyor! (P)vC veya (M)ultiplayer? ";
    char mode;
    cin >> mode;
    isVsComputer = (mode == 'P' || mode == 'p');

    printBoard(); 
    bool turnUser1 = true;

    while (!gameEnded()) {
        if (turnUser1) {
            char col;
            cout << "Sira User1 (X) - Sutun sec (A, B...): ";
            cin >> col;
            if (play(col)) {
                printBoard();
                turnUser1 = false;
            }
        } else {
            if (isVsComputer) {
                play(); 
                printBoard(); 
                turnUser1 = true;
            } else {
                char col;
                cout << "Sira User2 (O) - Sutun sec (A, B...): ";
                cin >> col;
                
                int cIndex = getColumnIndex(col);
                bool played = false;
                if (cIndex >= 0 && cIndex < cols) {
                    for (int i = rows - 1; i >= 0; --i) {
                        //INVALID kontrol
                        if (gameBoard[i][cIndex].getState() == EMPTY) {
                            gameBoard[i][cIndex].setState(USER2);
                            played = true;
                            break;
                        }
                    }
                }
                if(played) {
                    printBoard();
                    turnUser1 = true;
                }
                else cerr << "Gecersiz hamle veya sutun dolu!" << endl;
            }
        }
    }
    return 0;
}

bool ConnectFour::operator==(const ConnectFour& other) const {
    if (rows != other.rows || cols != other.cols) return false;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (!(gameBoard[i][j] == other.gameBoard[i][j])) return false;
        }
    }
    return true;
}

bool ConnectFour::operator!=(const ConnectFour& other) const {
    return !(*this == other);
}

int main() {
    srand(time(0));

    cout << "========================================" << endl;
    cout << "      CSE 241 - HW3 - 5 OBJECT TEST     " << endl;
    cout << "========================================" << endl;

    // 1. NESNE: Varsayilan (5x5)
    ConnectFour game1; 
    cout << "\n[NESNE 1] (Varsayilan 5x5) Olusturuldu." << endl;
    game1.play('C'); 
    game1.play();    
    game1.printBoard();
    

    // 2. NESNE: Parametreli (6x7)
    ConnectFour game2(6, 7);
    cout << "\n[NESNE 2] (6x7 Boyutlu) Olusturuldu." << endl;
    game2.play('A'); 
    game2.printBoard();

    // 3. NESNE: Dosyadan Okuma (Piramit Þekli)
    
    ConnectFour game3("board1.txt");
    cout << "\n[NESNE 3] (Dosyadan: board1.txt - Piramit) Olusturuldu." << endl;
    game3.printBoard(); 
    

    // 4. NESNE: (4x4)
    ConnectFour game4(4, 4);
    cout << "\n[NESNE 4] (Kucuk 4x4) Olusturuldu." << endl;
    game4.play('B'); 
    game4.printBoard();

    // 5. NESNE: Interaktif Oyun
    ConnectFour game5;
    cout << "\n[NESNE 5] (Interaktif) Olusturuldu." << endl;
    
    ConnectFour gameCopy = game1;
    if(game1 == gameCopy) cout << "Copy Constructor Testi Basarili." << endl;

    cout << "\nSimdi GAME 5 ile oyuna baslaniyor..." << endl;
    game5.playGame();
	game5.saveGame("game5_save.txt");
	
    return 0;
}
