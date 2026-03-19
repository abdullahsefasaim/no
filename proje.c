#include <stdio.h> 
#include <stdlib.h>
#include <ctype.h>
#define BG_GREEN "\033[42m"
#define BG_RED     "\033[41m"
#define BLACK_TXT "\033[30m"
#define WHITE_TXT "\033[37m"
#define RESET "\033[0m"
struct gamestate{
    int board[8][8];
    int currentturn;
};
void initboard(int board[8][8]);
void displayboard(int board[8][8]);
int validmovecheck(int board[8][8],int,int,char);
void makemove(int board[8][8],int,int,char);
void greedyfattyai(int board[8][8],char);
int isthereavalidmove(int board[8][8],char);
int main(){
    struct gamestate currentgame;
    currentgame.currentturn = 1;
    char playercolor=(currentgame.currentturn==1)?'B':'W';
    printf("-----WELCOME TO THE OTHELLO-----\n");
    initboard(currentgame.board);
    displayboard(currentgame.board);
    while(1){
        char rowchar;
        int colnumber;
        int row, col;
        if(isthereavalidmove(currentgame.board,'B')==0&&isthereavalidmove(currentgame.board,'W')==0){
            printf("\n-----THERE IS NO VALID MOVE IN GAME IS OVER-----\n");
            break;
        }
        if(currentgame.currentturn==1){
        printf("-----PLEASE ENTER YOUR MOVE----- \n");
        if (scanf(" %c%d", &rowchar, &colnumber) != 2) {
                while(getchar() != '\n'); 
                printf("-----PLEASE ENTER A VALID FORMAT-----\n");
                continue; 
            }
        rowchar=toupper(rowchar);
        col=colnumber-1;
        row=rowchar-'A';    
        if(0<validmovecheck(currentgame.board,row,col,playercolor)){
            makemove(currentgame.board,row,col,playercolor);
            displayboard(currentgame.board);
            currentgame.currentturn = 2;
        }
        else {
                printf("-----PLEASE ENTER A VALID MOVE-----\n");
            }
    }
        else if(currentgame.currentturn==2){
            char aicolor=(playercolor=='B')?'W':'B';
            greedyfattyai(currentgame.board,aicolor);
            displayboard(currentgame.board);
            currentgame.currentturn = 1;
        }
    }
    return 0;
}
void displayboard(int board[8][8]){
    printf("%s   %s",BG_RED,RESET);
    for(int i=0;i<8;i++){
        printf("%s%s    %d %s",BG_RED,BLACK_TXT,i+1,RESET);
    }
    printf("\n");
    for(int i=0;i <8;i++){
        printf("%s%s %c %s",BG_RED,BLACK_TXT,'A'+i, RESET);
            for(int j=0;j <8;j++){
          printf("%s%s    %c %s",BG_GREEN, BLACK_TXT,board[i][j], RESET);
        }
        printf("\n");
    }
}
void initboard(int board[8][8]){
    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            board[i][j]='-';
        }
    }
    board[3][3]='W';
    board[4][4]='W';
    board[3][4]='B';
    board[4][3]='B';
}
int validmovecheck(int board[8][8],int row,int col,char playercolor){
    int flippingstones=0;
    if (board[row][col] != '-') {
       return 0; 
    }
    char opponentcolor=(playercolor=='B')?'W':'B';
    int dr[] = {-1, -1, -1,  0, 0,  1, 1, 1}; 
    int dc[] = {-1,  0,  1, -1, 1, -1, 0, 1};
    for(int i=0;i<8;i++){
        int r=row+dr[i];
        int c=col+dc[i];
        int currentstones=0;
        int isthereopponent=0;
        while(0<=r&&r<8&&0<=c&&c<8&&board[r][c]==opponentcolor){
            isthereopponent=1; 
            currentstones++;
            r+=dr[i];
            c+=dc[i];
        }
        if(isthereopponent==1&&0<=r&&r<8&&0<=c&&c<8&&board[r][c]==playercolor){
            flippingstones+=currentstones;
         
        }
    }
    return flippingstones;
}
void makemove(int board[8][8],int row,int col,char playercolor){
    board[row][col]=playercolor;
    char oppenentcolor=(playercolor=='B')?'W':'B';
    int dr[]={-1,-1,-1,0,0,1,1,1};
    int dc[]={-1,0,1,-1,1,-1,0,1};
        for(int i=0;i<8;i++){
        int r=row+dr[i];
        int c=col+dc[i];
        int flipthosestones=0;
        while(0<=r&&r<8&&0<=c&&c<8&&board[r][c]==oppenentcolor){
            flipthosestones++;
            r+=dr[i];
            c+=dc[i];
        }
        if(flipthosestones>0&&0<=r&&r<8&&0<=c&&c<8&&board[r][c] == playercolor){
            int flipr=row+dr[i];
            int flipc=col+dc[i];
            for(int j=0;j<flipthosestones;j++){
                board[flipr][flipc] = playercolor;
                flipr+=dr[i];
                flipc+=dc[i];
            }
        }
    }
    
}
void greedyfattyai(int board[8][8],char aicolor){
    int maxflips=0;
    int maxrow=-1;
    int maxcol=-1;
    for(int r=0;r<8;r++){
        for(int c=0;c<8;c++){
            int currentflip=validmovecheck(board,r,c,aicolor);
            if(maxflips<currentflip){
                maxflips=currentflip;
                maxrow=r;
                maxcol=c;
            }
        }
    }
    if(0<maxflips){
        printf("\n-----AI PLAYING %c%d-----\n", maxrow + 'A', maxcol + 1);
        makemove(board,maxrow,maxcol,aicolor);
    }
    else{
        printf("\n-----AI CANNOT FIND A MOVE TO PLAY IT WILL PASS-----\n");
    }
}
int isthereavalidmove(int board[8][8],char playercolor){
    for(int r=0;r<8;r++){
        for(int c=0;c<8;c++){
            if(0<validmovecheck(board,r,c,playercolor)){
                return 1;
            }
        }
    }
    return 0;

}