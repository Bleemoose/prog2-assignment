#include "student.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
//printsmenu
void printMenu(){
   printf("\t=====Welcome to the menu=====\n");
   printf("Choose an option by entering the number next to the option you want to choose.\n\n");
   printf("1) Print all the students and their ids\n");
   printf("2) Print one student\n");
   printf("3) Update student's information\n");
   printf("4) Add a student\n");
   printf("5) Delete a student\n");
   printf("6) Save and Exit\n");
   return;
}

//saves list l to filenames
void save(char *filename, list* l){
   printf("Saving File...\n");

   FILE *fp = fopen(filename,"w");
   if (fp == NULL){
      printf("ERROR OPENING FILE\n");
      return;
   }

   node* temp = l->head;

   while (temp != NULL) {
      fwrite(temp->data.name, 1, sizeof(temp->data.name), fp);
      fwrite(&(temp->data.id), 1, sizeof(temp->data.id), fp);
      temp = temp->next;
   }
   fclose(fp);
   printf("File saved\n");
}

//loads data from filename to list that it returns , returns NULL in case of failure to load
list* load(char* filename) {
    printf("Loading File...\n");
    list* l = list_create();
    int stop;
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("File: %s not found or failed to load\n", filename);
        //free l in case of failed load
        free(l);
        return NULL;
    }

    student tempst;


    while (1) {
        stop = fread(tempst.name, sizeof(tempst.name), 1, fp);
        if (stop != 1)break;
        stop = fread(&(tempst.id), sizeof(tempst.id), 1, fp);
        if (stop != 1)break;

        addStudent(tempst,l);
    }
    fclose(fp);
    printf("File loaded\n");
    return l;
}



//print all students of a list
void printstudents(list* l) {
    node* buffernode = l->head;
    printf("Total students in list:%d\n", l->size);
    while (buffernode != NULL) {
        print(buffernode->data);
        buffernode = buffernode->next;
    }
    return;
}

//prints student
void print(student st){
   printf("Name:%s  ID:%d\n",st.name,st.id);
   return;
}

//adds st to list 
int addStudent(student st, list* l) {
    
    node* n = findStudent(st.id, l);
    if (n == NULL) {
        n = new_node();
        n->data = st;
        list_insertfirst(l, n);
        return 1;
    }
    return 0;
}

//finds student in list with the id and returns the node* it is in else it returns NULL
node* findStudent(int id, list* l) {
    node* nbuffer;
    nbuffer = l->head;
    while (nbuffer != NULL) {
        if (nbuffer->data.id == id) {
            return nbuffer;
        }
        nbuffer = nbuffer->next;
    }
    free(nbuffer);
    return NULL;
}

//deletes student with st.id , returns 1 is student with st.id was found and node was delete and 0 otherwise
int deleteStudent(student st, list* l){
    //we will manually look for the the node with st.id while keeping track of the previous node
    node* temp = l->head;
    node* prev= NULL;

    //check if head is the node we are looking for
    if (st.id == temp->data.id) {
        l->head = l->head->next;
        l->size--;
        free(temp);
        return 1;
    }

    while (temp != NULL && temp->data.id != st.id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) return 0;
    prev->next = temp->next;
    l->size--;
    free(temp);
    return 1;
}


//replaces data with st returns 1 if it is successful and 0 if it didnt find student with the right id
int updateStudent(student st, list* l){
    node* nbuffer = findStudent(st.id, l);
    if (nbuffer != NULL) {
        nbuffer->data = st;
        return 1;
    }
    return 0;

}



////////////////////////////////////////////

//create new node
node* new_node(){
   node* n = (node*)malloc(sizeof(node));
   assert(n);
   n->next=NULL;
   return n;
}

// create list
list* list_create(){ 
   list* l = (list*)malloc(sizeof(list));
   assert(l);
   l->head = NULL;
   l->size = 0;
   return l;
}

//inserts n node first in the list
void list_insertfirst(list* l, node* n) { 
   assert(l && n ); 
   n->next = l->head; 
   l->size++;
   l->head = n ; 

   return;
} 
