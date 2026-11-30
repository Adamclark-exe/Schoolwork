/* crimsoncream.c - Assignment 01
 * Author: Adam Clark
 */

#include <stdio.h>

void main(){
    int maxNum;
    puts("How high do we want to go? ");
    scanf("%d", &maxNum);

    int num = 1;

    for(int i = 1; i <= maxNum; i++){
        if (i%3 == 0 && i%5 == 0){
            puts("CrimsonCream");
        }
        else if (i%3 == 0)
        {
            puts("Crimson");
        }
        else if (i%5 == 0)
        {
            puts("Cream");
        }
        else{
            printf("%d\n", i);
        }
    }
}