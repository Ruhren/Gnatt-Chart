/******************************************************************************

                            Online C Compiler.
                Code, Compile, Run and Debug C program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <getopt.h>
#include <stdbool.h>
#include "function.h"

void line();
void printtasks(struct tasks listOfTasks[],int *numOftasks);
void gettinginput(struct tasks listOfTasks[],int *numOfTasks);
void editTasks(struct tasks listOfTasks[],int *numOfTasks);



int main(void)
{
    
    enum month months;
    struct tasks taskExample[10] = {
        {1, "Revise french", 2, 3, 0},
        {2, "Web work", 3, 5, 1, {5}},
        {3, "Stats Quiz", 6, 12, 2, {4 , 2}},
        {4, "Tutorial sheets", 6, 9, 3, {1, 2, 3}},
        {5, "Submit Assignment", 5, 5, 4, {1,2,3,4}}
    };
    int numOfTasksExample=5;

    int userchoice;//user's choice
    int numOfTasks;

    struct tasks listOfTasks[10];
    
    
    


    //Ruha:asking the users for inputts

    printf("Welcome to the Gantt Generator!! \n");
    printf("\n");
    

    printf("Would you like to use the test example or create your on Gantt from scratch ? yes=1 No=0\n");
    scanf("%d",&userchoice);
    getchar();

    if(userchoice==1)
    {
        //Ruha:displaying the example gatt diagram
        displayGnatt( taskExample,&numOfTasksExample,months);

        //Ruha:asking what the user wants to do with the example diagram
        char choiceExample[10];

        printf("If you wish to edit the Gantt please type \"edit\",\n If you wish to run a test, type \"test\"  \n or to exit, type \"quit\"and then press enter to execute your option\n");
        scanf("%s",choiceExample);
        getchar();

        while(strcmp(choiceExample,"quit")!=0)
        {
            if(strcmp(choiceExample,"edit")==0)
            {
                //Ruha:this lets the user edit 
                editTasks( taskExample, &numOfTasksExample);
                //Clear previous gantt diagram to display new one
                #ifdef _WIN32
                system("cls");  // Clears the screen in Windows
                #else
                system("clear");  // Clears the screen in Unix-like systems
                #endif
                //Ruha:display the new gantt diagram

                displayGnatt( taskExample, &numOfTasksExample,months);

            }
            else if(strcmp(choiceExample,"test")==0)
            {   
                test(taskExample, &numOfTasksExample);
            }
            else if(strcmp(choiceExample,"quit")==0)
            {
                 //quit
                  
                    break;       

            }
            else{
                printf("Invalid input please try again\n");
            }
            printf("\n");
            printf("If you wish to edit the Gantt please type \"edit\",\n If you wish to run a test, type \"test\"  \n or to exit, type \"quit\"and then press enter to execute your option\n");
            scanf("%s",choiceExample);
            getchar();
       
        }

       
        
    }
    else if(userchoice==0)
    {
        //Ruha:creating a new gatt diagram
        gettinginput(listOfTasks,&numOfTasks);

        //Ruha:displaying gantt diagram

        displayGnatt( listOfTasks,&numOfTasks,months);

        //Ruha:asking for what the user wants to do 

       
        char choice[10];
        printf("If you wish to edit the Gantt please type \"edit\",\n If you wish to run a test, type \"test\"  \n or to exit, type \"quit\"and then press enter to execute your option\n");
        scanf("%s",choice);
        getchar();

        while(strcmp(choice,"quit")!=0)
        {
            if(strcmp(choice,"edit")==0)
            {
                //Ruha:this lets the user edit 
                editTasks( listOfTasks, &numOfTasks);
                //Clear previous gantt diagram to display new one
                #ifdef _WIN32
                system("cls");  // Clears the screen in Windows
                #else
                system("clear");  // Clears the screen in Unix-like systems
                #endif
                //Ruha:display the new gantt diagram

                displayGnatt( listOfTasks,&numOfTasks,months);

            }
            else if(strcmp(choice,"test")==0)
            {   
                test(listOfTasks, &numOfTasks);
            }
            else if(strcmp(choice,"quit")==0)
            {
                 //quit
                 
                break;

            }
            else{
                printf("Invalid input please try again\n");
            }
            printf("\n");
            printf("If you wish to edit the Gantt please type \"edit\",\n If you wish to run a test, type \"test\"  \n or to exit, type \"quit\"and then press enter to execute your option\n");
            scanf("%s",choice);
            getchar();
       
        }
        
        

    }
    else
    {
        printf("Invalid input \n");
    }


    //ascii-art 


    FILE *file = fopen("picture.txt", "r");  // Open the file

    if (file == NULL) {  // Check if file opening failed
        printf("Error: Unable to open file\n");
        return 1;  // Exit with an error code
    }

    char line[256];  // Buffer to store each line
    while (fgets(line, sizeof(line), file)) {  // Read line by line
        printf("%s", line);  // Print each line
    }

    fclose(file);  // Close the file

    return 0;
}





