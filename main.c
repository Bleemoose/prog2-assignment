#include "student.h"
#include <string.h>
#include <stdio.h>

int main(int argc, char** argv){
    int usra;
    student tempst;
    node* ntemp;
    char path[500];
    list* l = NULL;
    if (argc != 2) {
        printf("Please insert as an argument only the name of the file that you want data to be saved into\n");
        return 0;
    }
    strcpy(path, argv[1]);



    if ((l = load(path)) == NULL) {
        l = list_create();
    }
    usra = 0;
    while (usra !=6) {
        printMenu();
        scanf("%d", &usra);
        while (getchar() != '\n');  // clear buffer (according to:https://www.geeksforgeeks.org/clearing-the-input-buffer-in-cc/)
        switch (usra){

        case 1:
            printstudents(l);
            break;
        case 2:
            printf("Please insert the student's id that you want to print\n");
            scanf("%d", &tempst.id);
            while (getchar() != '\n');
            ntemp = findStudent(tempst.id, l);
            if (ntemp != NULL) {
                print(ntemp->data);
            }
            else {
                printf("Could not find student with ID:%d\n", tempst.id);
            }
            break;
        case 3:
            printf("Please insert the student's id that you want to edit\n");
            scanf("%d", &tempst.id);
            while (getchar() != '\n');
            printf("Please insert new name\n");
            scanf("%[^\n]s",tempst.name );
            if (updateStudent(tempst, l) == 1) {
                printf("Udated student with %d successfuly\n", tempst.id);
            }
            else {
                printf("Could not find student with ID:%d\n", tempst.id);
            }
            break;
        case 4:
            printf("Please insert  new student's information\n");
            printf("ID:");
            scanf("%d", &tempst.id);
            while (getchar() != '\n');
            printf("Name:");
            scanf("%[^\n]s", tempst.name);
            if (addStudent(tempst, l) == 1) {
                printf("Student added successfully\n");
            }
            else {
                printf("Student with ID:%d already exists\n", tempst.id);
            }
            break;
        case 5:
            printf("Please insert the student's ID that you want to delete\n");
            scanf("%d", &tempst.id);
            while (getchar() != '\n');
            if (deleteStudent(tempst, l) == 1) {
                printf("Student deleted successfully\n");
            }
            else {
                printf("Could not find student with ID:%d\n", tempst.id);
            }
            break;
        case 6:
            save(path, l);
            break;
        }

    }
    return 0;
}