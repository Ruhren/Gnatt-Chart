#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "function.h"





//gnatt diagram creation, 
//1.prints a standard amount of lines
void line()
{
    for(int a=0;a<155;a++)
    {
        printf("-");
        
    }
    printf("\n");
}
//2.prints task and the appropriate information
void printtasks(struct tasks listOfTasks[],int *numOftasks)
{
    for(int c=0;c<*numOftasks;c++)
    {
        //prints task name
        printf("%-20s",listOfTasks[c].name);
        for(int i=0;i < 13;i++)
        {
            //finds the start month
            if(i+1==listOfTasks[c].startmonth)
            {
                for(int r=0;r<(listOfTasks[c].endmonth-listOfTasks[c].startmonth);r++)
                {
                    //prints XXX to denotes it is being done during these months
                    printf("|%-9s","XXX");
                    i++;// increases i to make sure that slot is marked as filled
                }
                printf("|%-9s","XXX");//marking the last slot seprately to avoid incrementing i to much
            }
            else if(i==12)
            {
                printf("|");
                if(listOfTasks[c].numOfDep>0)
                {
                    for(int k=0;k < listOfTasks[c].numOfDep ; k++)
                    {
                        //lists the number of dependancies
                        printf("%d  ",listOfTasks[c].dep[k]);
                    
                    }
                }
                else if(listOfTasks[c].numOfDep==0)
                {
                    printf("null");
                }
                
            }
            else
            {
                printf("|         ");//slots that are not marked
            }

        }
        printf("\n");
        line();
    }
    
    
}

//final complete gnatt creation function

void displayGnatt(struct tasks listOfTasks[],int *numOftasks,enum month today)
{
    
        line();
        
        printf("%20s","");
        for( today = january;today< 12; today++)
        {
            
            switch(today){
		case(january):
			printf("|%-9s", "January");
			break;
		case(february):
			printf("|%-9s", "February");
			break;
		case(march):
			printf("|%-9s", "March");
			break;
		case(april):
			printf("|%-9s", "April");
			break;
		case(may):
			printf("|%-9s", "May");
			break;
        case(june):
			printf("|%-9s", "June");
			break;
        case(july):
			printf("|%-9s", "July");
			break;
        case(august):
			printf("|%-9s", "August");
			break;
        case(september):
			printf("|%-9s", "September");
			break;
        case(october):
			printf("|%-9s", "October");
			break;
        case(november):
			printf("|%-9s", "November");
			break;
         case(december):
			printf("|%-9s", "December");
			break;

		default:
			break;

	}
        }
    
        printf("| Dependancies\t");
        printf("\n");
    
        line();
    
        printtasks(listOfTasks,numOftasks);
    
    
}
//getting the inputs into the struct arrray
void gettinginput(struct tasks listOfTasks[],int *numOfTasks)
{
    printf("How many tasks would you like to add ? (1-10) \n");
        scanf("%d",numOfTasks);
        getchar(); //prevents fgets from being skipped

        int i;
        for(i=0;i<*numOfTasks;i++)
        {
            //ID of taks

            listOfTasks[i].Id=i+1;
            
            printf("Please enter the task name :\n");
            //gets the name of the task
            fgets(listOfTasks[i].name,sizeof(listOfTasks[i].name),stdin);

            if (listOfTasks[i].name[strlen(listOfTasks[i].name) - 1] == '\n')
            {
                listOfTasks[i].name[strlen(listOfTasks[i].name) - 1] = '\0';
            }//adding null character instead of new line

            //getting the start month
            printf("Start month (1-12): \n");
            scanf("%d",&listOfTasks[i].startmonth);
            getchar();

            //getting the end month

            printf("End month (1-12): \n");
            scanf("%d",&listOfTasks[i].endmonth);
            getchar();

            //number of dependencies 

            printf("Enter how  many dependencies this task has \n");
            scanf("%d",&listOfTasks[i].numOfDep);
            getchar();

            if(listOfTasks[i].numOfDep>0)
            {
                printf("Enter dependent task ID\n");

                int j;
                for(j=0;j<listOfTasks[i].numOfDep;j++)
                {
                    scanf("%d",&listOfTasks[i].dep[j]);
                    getchar();
                }
            }
        }

}

//editing a task

void editTasks(struct tasks listOfTasks[],int *numOfTasks)
{
    char taskName[30];
    printf("Please enter the task name you which to change exactly \n");

    fgets(taskName,sizeof(taskName),stdin);
    if (taskName[strlen(taskName) - 1] == '\n')
     {
        taskName[strlen(taskName) - 1] = '\0';
     }//adding null character instead of new line

    //locate the task in the array

    for(int i=0;i<*numOfTasks;i++)
    {
        if(strcmp(taskName,listOfTasks[i].name)==0)
        {
            printf("Please enter the new task name or write its old one \n");
            fgets(listOfTasks[i].name,sizeof(listOfTasks[i].name),stdin);//gets the name of the task

            if (listOfTasks[i].name[strlen(listOfTasks[i].name) - 1] == '\n')
            {
                listOfTasks[i].name[strlen(listOfTasks[i].name) - 1] = '\0';
            }//adding null character instead of new line

            //getting the start month
            printf("Start month (1-12): \n");
            scanf("%d",&listOfTasks[i].startmonth);
            getchar();

            //getting the end month

            printf("End month (1-12): \n");
            scanf("%d",&listOfTasks[i].endmonth);
            getchar();

            //number of dependencies 

            printf("Enter how  many dependencies this task has \n");
            scanf("%d",&listOfTasks[i].numOfDep);
            getchar();

            if(listOfTasks[i].numOfDep>0)
            {
                printf("Enter dependent task ID\n");

                int j;
                for(j=0;j<listOfTasks[i].numOfDep;j++)
                {
                    scanf("%d",&listOfTasks[i].dep[j]);
                    getchar();
                }
            }
        }
    }
}

// function to check whether the current task id has been visited
bool isVisited(int taskId, int visited[], int visitedCount) {
    // loops through the visited array to check whether it containst the task passed as a paramater
    for (int i = 0; i < visitedCount; i++) {
        if (visited[i] == taskId) {
            return true;
        }
    }
    return false;
}

// function to check whether a circular dependency exists using recursion
bool testForCircularDependency(struct tasks Task, struct tasks listOfTasks[], int visited[], int visitedCount) {
    // calls the isVisited function to check whether the current dependency already occurs in the path
    bool circularDependencyFound = false;
    if (isVisited(Task.Id, visited, visitedCount)) {
        // if it does it prints that it has detected a circular dependency and prints its path
        circularDependencyFound = true;
        printf("Circular dependency detected: ");
        for (int i = 0; i < visitedCount; i++) {
            printf("%d -> ", visited[i]);
        }
        printf("%d\n", Task.Id);
        return true;
    }

    // updates the visited array with the current dependency
    visited[visitedCount] = Task.Id;
    visitedCount++;

    //base case for the recursion (if the task has no dependencies then the recursion will stop)
    if (Task.numOfDep == 0) {
        return false;
    }
    
     for(int i = 0; i < Task.numOfDep; i++){
        int depId = Task.dep[i];
        // calls itself recursively to check for a circular dependency
        if (testForCircularDependency(listOfTasks[depId - 1], listOfTasks, visited, visitedCount)) {
            return true;
        }
    }

    return false;

}

// function which takes asks the user which test it wants to test and then calls testForCircularDependency
void test(struct tasks listOfTasks[], int *numOfTasks){
    int taskID, visited[10], visitedCount = 0;

    // error handling while loop
    while(1 == 1){
        bool testComplete = false;
        printf("Please enter the ID of the task you want to test ");

        scanf("%d", &taskID);
        //locates the task which the user wants to test in listOfTasks
        for(int i = 0; i < *numOfTasks; i++){
            if(taskID == listOfTasks[i].Id){
                if(!testForCircularDependency(listOfTasks[i], listOfTasks, visited, visitedCount)){
                    printf("No circular dependency found\n");
                }

                testComplete = true;
                break;

            }

        }
        if(testComplete){
            break;
        }
        else{
            printf("Please select a valid ID\n");
        }
    }

}

