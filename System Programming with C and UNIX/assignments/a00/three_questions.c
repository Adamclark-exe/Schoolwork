/* three_questions.c - Answers three questions
Author: Adam Clark
*/

#include <stdio.h>
#include <string.h>

void three_questions(char name[], char color[], char quest[]) {
        char nTag[25]="NAME: ";
        char cTag[25]="COLOR: ";
        char qTag[100]="QUEST: ";
        strcat(nTag, name);
        strcat(cTag, color);
        strcat(qTag, quest);
        printf("%s\n", nTag);
        printf("%s\n", cTag);
        printf("%s\n", qTag);
}

void main(char name[], char color[], char quest[]){
        char name[20],color[20],quest[100];
        scanf("%s %s ", name, color);
        scanf("%s\n", quest);
        three_questions(name,color,quest);
        return 0;
}