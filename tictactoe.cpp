#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>
#include <vector>
using namespace std;


void createBoard(vector<vector<char>> boardMatrix, int n){
    for(int i = 0; i< n; i++){
        for(int j = 0; j< n; j++){
            if (j == n -1){
                cout<<boardMatrix[i][j] <<endl;
                continue;
            } 
            cout<<boardMatrix[i][j] <<"  |  ";
        }
        if (i == n -1){
            cout<<endl;
            continue;
        }
        cout<<"-----------------"<<endl;
    }
}
vector<vector<char>> createMatrix(int n){
    vector<vector<char>> matrix(n, vector<char>(n));    //tạo matrix với n dòng và n cột
    for (int i = 0; i< (n*n); i++){
        matrix[i/n][i%n] = i + '0';
    }
    createBoard(matrix, n);
    return matrix;
};

class Player {
public:
    string playerName;

    // Constructor: Giúp tạo Player nhanh từ string
    Player(string name) {
        playerName = name;
    }
};
vector<Player> Player_arr;

bool checkWin(vector<vector<char>> &board, int n){
    
    bool winFlag = 0;
    int countValid = 1;
    //Check hàng
    for (int i =0; i< n; i++){
        int row = board[i][0];
        for (int j =1; j < n; j++){
            if (board[i][j] == row){
                countValid ++;
                if (countValid == n){
                    return winFlag = 1;
                }
            };
        }
        countValid = 1;
    }

    countValid = 1;
    //check cột
    for (int i =0; i< n; i++){
        int col = board[0][i];
        for (int j =1; j < n; j++){
            if (board[j][i] == col){
                countValid ++;
                if (countValid == n){
                    return winFlag = 1;
                }
            };
        }
        countValid = 1;
    }


    countValid = 1;
    //check đường chéo chính
    int posDiag = board[0][0];
    for (int i =1; i< n;i++){
        if (board[i][i] == posDiag){
            countValid ++;
            if (countValid == n){
                return winFlag = 1;
            }
        };
    }

    countValid = 1;
    //check đường chéo phụ
    int negDiag = board[0][n-1];
    for (int i = 1; i< n;i++){
        if (board[i][n - i - 1] == negDiag){
            countValid ++;
            if (countValid == n){
                return winFlag = 1;
            }
        };
    }

    return winFlag = 0;
}

void game(vector<Player>& array, vector<vector<char>>& board, int n){
    bool WinFlagA = 0, WinFlagB = 0;
    bool turnFlag=0;
    int input;
    int countTurn = 1;
    while (WinFlagA == WinFlagB){
        if (turnFlag == 0){
            cout<<array[0].playerName<<" enter move: ";
            cin>> input;
            board[input/3][input%3] = 'X';
            WinFlagA = checkWin(board,n);
            turnFlag = 1;
            createBoard(board, n);
        } else if(turnFlag == 1){
            cout<<array[1].playerName<<" enter move: ";
            cin>> input;
            board[input/3][input%3] = 'O';
            WinFlagB = checkWin(board,n);
            turnFlag = 0;
            createBoard(board, n);
        }
        if (countTurn == n*n) break;
        countTurn++;
    }
    if (WinFlagA) cout<<"A wins"<<endl;
    else if (WinFlagB) cout<<"B wins"<<endl;
    else cout<<"Draw"<<endl;
}
int main(){
    int n = 3;
    vector<vector<char>> matrix = createMatrix(n);
    for(vector<char> row:matrix){
        for(char i:row){
            cout<<i<<" ";
        }
    }
    cout<<endl;
    string inputPlayer1;
    cout<<"Input player 1: ";
    getline(cin, inputPlayer1);
    Player_arr.push_back(inputPlayer1);
    
    string inputPlayer2;
    cout<<"Input player 2: ";
    getline(cin, inputPlayer2);
    Player_arr.push_back(inputPlayer2);

    game(Player_arr, matrix, 3);
}