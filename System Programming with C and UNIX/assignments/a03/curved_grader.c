/* basic_grader.c - Assignment 03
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
 char* undergraduate_final_grade(int points_earned, int points_possible){
 float score = ((float)points_earned/(float)points_possible)*100;
 if (score > 100 || points_earned > points_possible || points_earned < 0 || points_possible < 0 )
 {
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
 char* masters_final_grade(int points_earned, int points_possible){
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
 char* doctoral_final_grade(int points_earned, int points_possible){
 float score = ((float)points_earned/(float)points_possible)*100;
 if (score > 100 || points_earned > points_possible || points_earned < 0 || points_possible < 0 )
 {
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
 
 //function for determining the curved grades
 int* curve_grades(int number_students, int scores[], int point_possible, float target_percent){
     int highest_score;
     int lowest_score;
     int curve = point_possible - highest_score;

     int * lsinxptr = &lsinx;  //index of the lowest marked student
     int * precls = &scores[*lsinxptr]; //pre-curve grade of the lowest marked student
     int * postcls = &curved_scores[*lsinxptr]; //post-curve grade of the lowest marked student
     int * hsinxptr = &hsinx; //index of the highest marked student
     int * prechs = &scores[*hsinxptr]; // pre-curve grade of the highest marked student
     int * postchs = &curved_scores[*hsinxptr]; //post-curve grade of the highest marked student
   
     //Find highest score(itterate through and compare)
     for(int i=0; i < scores[number_students]; i++){
         if (scores[i]>highest_score)
         {
             highest_score = scores[i];
             hsinx = i;
         }
     }
     printf(" Highest: %s", highest_score);
 
     //find the lowest score
     for(int i=0; i < scores[number_students]; i++){
         if (scores[i]<lowest_score)
         {
             lowest_score = scores[i];
             lsinx = i;
         }
     }
     printf("Lowest: %s", lowest_score);
    

     //find the difference between the top score and the points possible
     curve = point_possible-highest_score;
     printf("Curve: %s", curve);
 
     //iterate and add the curve to the scores
     for (int i = 0; i < scores[number_students]; i++)
     {
         curved_scores[i] += curve;
     }
     

     //calculate the average scores
     float sum;
     for (int i = 0; i < scores[number_students]; i++)
     {
         sum += scores[i];
         average = sum / number_students;
     }
     for (int i = 0; i < scores[number_students]; i++)
     {
         sum += curved_scores[i];
         pc_average = sum / number_students;
     }

     printf("Average: %s", average):

 }



 /*
 int create_padding(int argument){
     int padding_len = (argument - PRINT_FIELD_WIDTH) / 2;
     return padding_len;
 }
 
 void print_report(int padding_len, char* classification_string){
 
     
     
     for (int i = 0; i < PRINT_FIELD_WIDTH; i++)
     {
         printf("-");
     }
     
     printf("\n|");
 
     for (int i = 0; i < padding_len; i++)
     {
         printf(" ");
     }
 
     printf("\n%s", classification_string);
 
     for (int i = 0; i < padding_len; i++)
     {
         printf(" ");
     }
 
     printf("|");
 
     for (int i = 0; i < PRINT_FIELD_WIDTH; i++)
     {
         printf("-");
     }
 
     printf("\n%s", "| Student Number | Points Earned  |   Original %%   | Original Grade |    Curved %%    |  Curved Grade  |");
 
     for (int i = 0; i < PRINT_FIELD_WIDTH; i++)
     {
         printf("-");
     }
     
     printf("\n|");
 
     for (int i = 0; i < padding_len; i++)
     {
         printf(" ");
     }
 
     printf("\n\nCURVING DATA\n");
     printf("Original Points Possible: %d\n", points_possible);
     printf("Original Average Points: %f\n", average);
     printf("Original Average %%: %.3f\n", average * 100 );
 
     //printf("\n%d\n", "Target points earned: %d",\ );
     printf("Target Average: %.3f\n", target_percent);
     printf("Curved Average: %.3f\n\n", pc_average * 100);
 
     printf("Grade outliers:\n");
 }
 
 */



 int main(){
 //prompt user for type of student, points earned, and points possible. Then run respective functions
 scanf("%c %d", &classification_code, &number_students);
     switch(classification_code){
         case 'U':
             //printf("%s", undergraduate_final_grade(points_earned, points_possible));
             create_padding(27);
             print_report(create_padding(27), "UNDERGRADUATE");
             break;
         case 'G':
             //printf("%s",masters_final_grade(points_earned, points_possible));
             create_padding(21);
             print_report(create_padding(21), "MASTERS");
             break;
         case 'D':
             //printf("%s",doctoral_final_grade(points_earned, points_possible));
             create_padding(22);
             print_report(create_padding(27), "DOCTORS");
             break;
         default:
             puts("Invalid Classification");
     }

 for (int i = 0; i < number_students; i++)
 {
     scanf("%i", &scores[i]);
 
 }
 
 scanf("%d %f", &points_possible, &target_percent);
 }