
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 30

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"

typedef struct {
    int mine;
    int revealed;
    int flagged;
    int adj;
} Cell;

typedef struct {
    int rows, cols, mines;
    int firstMove;
    int revealedCount;
    time_t startTime;
} GameState;

Cell board[MAX][MAX];
GameState game;

void clearScreen(){ printf("\033[2J\033[H"); }

int inBounds(int r,int c){
    return r>=0 && r<game.rows && c>=0 && c<game.cols;
}

void calculateAdj(){
    for(int r=0;r<game.rows;r++){
        for(int c=0;c<game.cols;c++){
            board[r][c].adj=0;
            if(board[r][c].mine) continue;

            for(int dr=-1;dr<=1;dr++){
                for(int dc=-1;dc<=1;dc++){
                    int nr=r+dr,nc=c+dc;
                    if(inBounds(nr,nc) && board[nr][nc].mine)
                        board[r][c].adj++;
                }
            }
        }
    }
}

void placeMines(int sr,int sc){
    int placed=0;

    while(placed<game.mines){
        int r=rand()%game.rows;
        int c=rand()%game.cols;

        if(board[r][c].mine) continue;

        if(abs(r-sr)<=1 && abs(c-sc)<=1)
            continue;

        board[r][c].mine=1;
        placed++;
    }

    calculateAdj();
}

void reveal(int r,int c){
    if(!inBounds(r,c)) return;
    if(board[r][c].revealed || board[r][c].flagged) return;

    board[r][c].revealed=1;
    game.revealedCount++;

    if(board[r][c].adj!=0) return;

    for(int dr=-1;dr<=1;dr++)
        for(int dc=-1;dc<=1;dc++)
            if(dr||dc)
                reveal(r+dr,c+dc);
}

int checkWin(){
    return game.revealedCount == game.rows*game.cols-game.mines;
}

void saveGame(){
    FILE *f=fopen("save.dat","wb");
    if(!f) return;

    fwrite(&game,sizeof(game),1,f);
    fwrite(board,sizeof(board),1,f);

    fclose(f);
}

int loadGame(){
    FILE *f=fopen("save.dat","rb");
    if(!f) return 0;

    fread(&game,sizeof(game),1,f);
    fread(board,sizeof(board),1,f);

    fclose(f);
    return 1;
}

void printCell(Cell *cell,int showAll){

    if(showAll && cell->mine){
        printf(RED " * " RESET);
        return;
    }

    if(cell->flagged){
        printf(YELLOW " F " RESET);
        return;
    }

    if(!cell->revealed){
        printf("[] ");
        return;
    }

    if(cell->mine){
        printf(RED " X " RESET);
        return;
    }

    if(cell->adj==0){
        printf(" . ");
        return;
    }

    switch(cell->adj){
        case 1: printf(BLUE " 1 " RESET); break;
        case 2: printf(GREEN " 2 " RESET); break;
        case 3: printf(RED " 3 " RESET); break;
        case 4: printf(MAGENTA " 4 " RESET); break;
        default: printf(CYAN " %d " RESET,cell->adj);
    }
}

void printBoard(int showAll){
    clearScreen();

    long elapsed=time(NULL)-game.startTime;

    printf(CYAN);
    printf("=====================================================\n");
    printf("                 ADVANCED MINESWEEPER\n");
    printf("=====================================================\n");
    printf(RESET);

    printf("Mines: %d   Revealed: %d   Time: %ld sec\n\n",
           game.mines,game.revealedCount,elapsed);

    printf("    ");
    for(int c=0;c<game.cols;c++)
        printf("%3d",c);
    printf("\n");

    for(int r=0;r<game.rows;r++){

        printf("%3d ",r);

        for(int c=0;c<game.cols;c++)
            printCell(&board[r][c],showAll);

        printf("\n");
    }

    printf("\nCommands:\n");
    printf("open r c\n");
    printf("flag r c\n");
    printf("save\n");
    printf("quit\n\n");
}

void initGame(int r,int c,int m){
    memset(board,0,sizeof(board));

    game.rows=r;
    game.cols=c;
    game.mines=m;
    game.firstMove=1;
    game.revealedCount=0;
    game.startTime=time(NULL);
}

void hallOfFame(long sec){

    FILE *f=fopen("scores.txt","a");

    if(f){
        fprintf(f,"%ld\n",sec);
        fclose(f);
    }
}

int main(){

    srand((unsigned)time(NULL));

    printf(CYAN "====================================\n" RESET);
    printf(CYAN "      ADVANCED MINESWEEPER\n" RESET);
    printf(CYAN "====================================\n" RESET);

    printf("1. Easy (9x9,10)\n");
    printf("2. Medium (16x16,40)\n");
    printf("3. Hard (24x24,99)\n");
    printf("4. Custom\n");
    printf("5. Load Saved Game\n");
    printf("\nChoice: ");

    int choice;
    scanf("%d",&choice);

    if(choice==5){
        if(!loadGame()){
            printf("No save found.\n");
            return 0;
        }
    }
    else if(choice==1) initGame(9,9,10);
    else if(choice==2) initGame(16,16,40);
    else if(choice==3) initGame(24,24,99);
    else{
        int r,c,m;

        printf("Rows: "); scanf("%d",&r);
        printf("Cols: "); scanf("%d",&c);
        printf("Mines: "); scanf("%d",&m);

        if(r<2||c<2||r>30||c>30){
            printf("Invalid size.\n");
            return 0;
        }

        initGame(r,c,m);
    }

    char cmd[32];

    while(1){

        printBoard(0);

        printf("> ");

        if(scanf("%31s",cmd)!=1) break;

        if(strcmp(cmd,"quit")==0){
            break;
        }

        if(strcmp(cmd,"save")==0){
            saveGame();
            printf("Saved.\n");
            continue;
        }

        int r,c;
        scanf("%d %d",&r,&c);

        if(!inBounds(r,c))
            continue;

        if(strcmp(cmd,"flag")==0){

            if(!board[r][c].revealed)
                board[r][c].flagged=!board[r][c].flagged;
        }

        else if(strcmp(cmd,"open")==0){

            if(game.firstMove){
                placeMines(r,c);
                game.firstMove=0;
            }

            if(board[r][c].mine){

                printBoard(1);

                printf(RED "\nGAME OVER!\n" RESET);
                return 0;
            }

            reveal(r,c);

            if(checkWin()){

                printBoard(1);

                long sec=time(NULL)-game.startTime;

                hallOfFame(sec);

                printf(GREEN "\nYOU WIN!\n" RESET);
                printf("Time: %ld sec\n",sec);

                return 0;
            }
        }
    }

    return 0;
}
