#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#define MAX 100

int cost[MAX][MAX];
char b[MAX][MAX];

void LRS(char *X, int m){
    for(int i = 0; i <= m; i++)
        cost[i][0] = 0;
    for(int j = 0; j <= m; j++)
        cost[0][j] = 0;

    for(int i = 1; i <= m; i++){
        for(int j = 1; j <= m; j++){
            if(X[i-1] == X[j-1] && i != j){
                cost[i][j] = cost[i-1][j-1] + 1;
                b[i][j] = 'd';
            }
            else if(cost[i-1][j] >= cost[i][j-1]){
                cost[i][j] = cost[i-1][j];
                b[i][j] = 'v';
            }
            else{
                cost[i][j] = cost[i][j-1];
                b[i][j] = 'h';
            }
        }
    }
}

void printLRS(char b[MAX][MAX], char *X, int i, int j){
    if(i == 0 || j == 0)
        return;

    if(b[i][j] == 'd'){
        printLRS(b, X, i-1, j-1);
        printf("%c", X[i-1]);
    }
    else if(b[i][j] == 'v'){
        printLRS(b, X, i-1, j);
    }
    else if(b[i][j] == 'h'){
        printLRS(b, X, i, j-1);
    }
}

int main(){
    char X[MAX];
    printf("Enter a string: ");
    scanf("%s", X);
    int m = strlen(X);
    LRS(X, m);
    printf("Length of Longest Repeating Subsequence: %d\n", cost[m][m]);
    printf("Longest Repeating Subsequence: ");
    printLRS(b, X, m, m);
    printf("\n");
    return 0;
}
