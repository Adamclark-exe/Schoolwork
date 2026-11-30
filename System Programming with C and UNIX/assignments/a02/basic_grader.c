/* basic_grader.c - Assignment 02
 * Author: Adam Clark
 */

 #include <stdio.h>

 char classification_code;
 int points_earned;
 int points_possible;
 
 //function prototype for Undergraduate grading scale
 char * undergraduate_final_grade(int points_earned, int points_possible){
 float score = ((float)points_earned/(float)points_possible)*100;
 if (score > 100 || points_earned > points_possible || points_earned < 0 || points_possible < 0 ){
     return "Invalid Score";
 }
 
 if (score == 100)
 {
     return "A+";
 }
 else if (score >= 95)
 {
     return "A";
 }
 else if (score >= 90)
 {
     return "A-";
 }
 else if (score >= 87)
 {
     return "B+";
 }
 else if (score >= 84)
 {
     return "B";
 }
 else if (score >= 80)
 {
     return "B-";
 }
 else if (score >= 77)
 {
     return "C+";
 }
 else if (score >= 74)
 {
     return "C";
 }
 else if (score >= 70)
 {
     return "C-";
 }
 else if (score >= 67)
 {
     return "D+";
 }
 else if (score >= 64)
 {
     return "D";
 }
 else if (score >= 60)
 {
     return "D-";
 }
 else if (score < 60 && score >= 0)
 {
     return "F";
 }
 else
 {
     return "Invalid Score";
 }
 }
 
 //function for Graduate grading scale
 char * masters_final_grade(int points_earned, int points_possible){
 float score = ((float)points_earned/(float)points_possible)*100;
 if (score > 100 || points_earned > points_possible || points_earned < 0 || points_possible < 0 ){
     return "Invalid Score";
 }
 
 if (score > 95)
 {
     return "A";
 }
 else if (score >= 90)
 {
     return "A-";
 }
 else if (score >= 87)
 {
     return "B+";
 }
 else if (score >= 84)
 {
     return "B";
 }
 else if (score >= 80)
 {
     return "B-";
 }
 else if (score >= 77)
 {
     return "C+";
 }
 else if (score >= 74)
 {
     return "C";
 }
 else if (score >= 70)
 {
     return "C-";
 }
 else if (score < 70)
 {
     return "F";
 }
 else
 {
     return "Invalid Score";
 }
 }
 
 //function for Doctorate grading scale
 char * doctoral_final_grade(int points_earned, int points_possible){
 float score = ((float)points_earned/(float)points_possible)*100;
 if (score > 100 || points_earned > points_possible || points_earned < 0 || points_possible < 0 ){
     return "Invalid Score";
 }
 
 if (score >= 97)
 {
     return "A";
 }
 else if (score >= 94)
 {
     return "A-";
 }
 else if (score >= 90)
 {
     return "B+";
 }
 else if (score >= 87)
 {
     return "B";
 }
 else if (score >= 84)
 {
     return "B-";
 }
 else if (score >= 80)
 {
     return "C+";
 }
 else if (score >= 77)
 {
     return "C";
 }
 else if (score >= 74)
 {
     return "C-";
 }
 else if (score < 74)
 {
     return "F";
 }
 else
 {
     return "Invalid Score";
 }
 }
 
 void main(){
 //prompt user for type of student, points earned, and points possible. Then run respective functions
 scanf("%c%d%d", &classification_code, &points_earned, &points_possible);
     switch(classification_code){
         case 'U':
             printf("%s", undergraduate_final_grade(points_earned, points_possible));
             break;
         case 'G':
             printf("%s",masters_final_grade(points_earned, points_possible));
             break;
         case 'D':
             printf("%s",doctoral_final_grade(points_earned, points_possible));
             break;
         default:
             puts("Invalid Classification");
     }
 }