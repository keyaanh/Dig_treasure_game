#include<stdio.h>
#include<stdlib.h>
#include<time.h>

char grid[5][5];
int treasureRow;
int treasureCol;

void printGrid() {
    int i, j;
    for(i = 0; i < 5; i++) {
        for(j = 0; j < 5; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void initGrid() {
    int i, j;
    for(i = 0; i < 5; i++) {
        for(j = 0; j < 5; j++) {
            grid[i][j] = 'O';
        }
    }
}

void placeTreasure() {
    treasureRow = (rand() % 4) + 1;
    treasureCol = rand() % 5;
}

int main() {
    char choice;
    int playerRow, playerCol;
    int tries;
    char move;
    int newRow, newCol;
    
    srand(time(NULL));
    
    printf("Ahoy matey! Are ye ready to dig for treasure? Press 'q' to quit or any other key to continue:\n");
    scanf(" %c", &choice);
    
    while(choice != 'q') {
        
        initGrid();
        placeTreasure();
        tries = 7;
        
        printf("Here is the dig site:\n");
        printf("01234\n");
        printGrid();
        
        printf("Choose where you want to start. Input a number between 0 and 4: ");
        scanf("%d", &playerCol);
        playerRow = 0;
        
        grid[playerRow][playerCol] = 'v';
        printGrid();
        
        while(tries > 0) {
            printf("Choose which direction you want to dig. d for down, l for left, and r for right: ");
            scanf(" %c", &move);
            
            newRow = playerRow;
            newCol = playerCol;
            
            if(move == 'd') {
                newRow++;
            } else if(move == 'l') {
                newCol--;
            } else if(move == 'r') {
                newCol++;
            }
            
            if(newRow < 0 || newRow > 4 || newCol < 0 || newCol > 4) {
                continue;
            }
            
            grid[playerRow][playerCol] = ' ';
            
            playerRow = newRow;
            playerCol = newCol;
            tries--;
            
            if(playerRow == treasureRow && playerCol == treasureCol) {
                grid[playerRow][playerCol] = '*';
                printGrid();
                printf("Good job laddie, you found treasure!\n");
                break;
            } else {
                grid[playerRow][playerCol] = 'v';
                printGrid();
                if(tries > 0) {
                    printf("Tries left: %d\n", tries);
                }
            }
        }
        
        if(tries == 0 && !(playerRow == treasureRow && playerCol == treasureCol)) {
            printf("You ran out of tries, lad! We'll find treasure next time!\n");
        }
        
        printf("Yarr, that was a tough one! Wanna dig for more? Press 'q' to quit or any other key to continue:\n");
        scanf(" %c", &choice);
        
    }
    
    printf("Godspeed!\n");
    
    return 0;
}