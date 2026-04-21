#define MAXSTRING 100
#define _CRT_SECURE_NO_DEPRECATE
typedef struct{
   char name[MAXSTRING];
   int id;
}student;
typedef struct NODE{
    student data;
    struct NODE* next;
}node;
typedef struct LIST {
    node* head;
    int size;
}list;






void printMenu();

void print(student st);

void printstudents(list* l);

list* load(char *filename); //ανάκτηση λίστας φοιτητών από αρχείο

void save(char *filename, list* l); //αποθήκευση λίστας φοιτητών σε αρχείο

int addStudent(student st, list* l); //προσθήκη νέου student

node* findStudent(int id, list* l); //αναζήτηση του student από το array με βάση το id 

int deleteStudent(student st, list* l); //διαγραφή με βάση το st.id

int updateStudent(student st, list* l); //ανανέωση με βάση το st.id

//////////////////////////////////////////////////////
node* new_node();//create new node
list* list_create(); // create list

void list_insertfirst(list* l, node* n);//inserts n node first in the list
void copy_node_and_list_insertfirst(list* l, node* n);//copies n node and inserts it first in the list