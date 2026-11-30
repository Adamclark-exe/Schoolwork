NOTE: CODE IS NOT YET FULLY DEBUGGED DUE TO COMPILER ISSUES, BUT ALL OF THE CODE LOGIC SHOULD BE THERE.

Basic Grader.c Psuedocode [OLD]

INITIALIZE Classification_code, points_earned variables
PROTOTYPE functions that check Undergraduate, masters, and doctoral final grades. Also checks for invalid grades
SCAN user input for classification
CALL Respective function
RETURN Letter Grade or Invalid respectively



basic_grader.c Psuedocode [NEW]

IMPORT stdio.h and string.h libraries
DEFINE field widths
INITIALIZE classification_code; points_earned; points_possible; number_students; target_percent; scores[99]; curved_scores[99]; average; pc_average; lsinx; hsinx; variables
PROTOTYPE functions to:
- calculate each type of students' grade
- calculate and create array of the curved grades and track outlier data
- create field width padding for table print output
- print the report table
INITIALIZE main() and take user inputs, up to 99 students.
CALL padding, grading, and curving functions
PRINT report based on user inputs



Three_questions.c Pseudocode [NEW]

IMPORT stdio.h and string.h libraries
PROTOTYPE three_questions() function
INITIALIZE name, color, and quest tags
CONCATINATE tags to user inputs using strcat()
PRINT new concatinated strings
INITIALIZE main() 
SCAN for user inputs
CALL three_questions() function
