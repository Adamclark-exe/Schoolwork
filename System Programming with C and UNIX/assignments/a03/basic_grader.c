/* curved_grades.c - Assignment 03
 * Author: Adam Clark
 */

 #include <stdio.h>
 #include <string.h>

 #define PRINT_FIELD_WIDTH  103
 #define SUB_FIELD_WIDTH  16
 #define OUTLIER_FIELD_WIDTH  54
 
 char classification_code;
 int points_earned;
 int points_possible;
 int number_students;
 float target_percent;
 int scores[99];
 int curved_scores[99];
 float average;
 float pc_average;
 int lsinx;
 int hsinx;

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
 
 void curve_grades(int number_students, int scores[], int point_possible, float target_percent){
    int highest_score;
    int lowest_score;
    int curve = point_possible-highest_score; //find the difference between the top score and the points possible
  
    //Find highest score(itterate through and compare)
    for(int i=0; i < scores[number_students]; i++){
        if (scores[i]>highest_score)
        {
            highest_score = scores[i];
            hsinx = i;
        }
    }

    //find the lowest score
    for(int i=0; i < scores[number_students]; i++){
        if (scores[i]<lowest_score)
        {
            lowest_score = scores[i];
            lsinx = i;
        }
    }

    //iterate and add the curve to the scores
    for (int i = 0; i < scores[number_students]; i++)
    {
        curved_scores[i] += curve;
    }
    
    //calculate the pre-curve average
    float sum;
    for (int i = 0; i < scores[number_students]; i++)
    {
        sum += scores[i];
        average = sum / number_students;
    }

    //calculate the post-curve average
    for (int i = 0; i < scores[number_students]; i++)
    {
        sum += curved_scores[i];
        pc_average = sum / number_students;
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