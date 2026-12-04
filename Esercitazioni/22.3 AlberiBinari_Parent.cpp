#include <cstdlib>
#include <iostream>
using namespace std;
//definizione di un albero binario
typedef struct Node {
  int dato;
  Node * parent;
  Node * left;
  Node * right;
  Node(int d) {
     dato = d;
     parent = NULL;
     left = right = NULL;
  }
}Node; 

typedef Node* Tree;

//costrisce un albero binario non ordinato
Tree Costruisci_Albero(int ETICHETTA,Tree T,Tree S,Tree D) {
	Tree radice;
	radice = (Node *) malloc(sizeof(Node)); //chiede l'indirizzo di una nuova cella di memoria
	radice->dato = ETICHETTA;
	radice->parent = T;
	radice->left = S;
	radice->right = D;
	return (radice);
}
//restituisce il numero dei nodi dell'albero
int ContaNodi(Tree radice) {
	if(radice==NULL) return(0);
	else return(1 + ContaNodi(radice->left) + ContaNodi(radice->right));
}
//calcolo dell'altezza di un albero
int height (Tree radice) {
   if (radice == NULL) return -1;
   int u = height(radice->left); // ordine non importante 
   int v = height(radice->right);
   if (u > v) return u+1;
   return v + 1;
}
//lunghezza del cammino di un albero
int path_length_recur(Tree radice, int h) {
   if (radice == NULL) return 0;
   int ll = path_length_recur(radice->left, h+1);
   int lr = path_length_recur(radice->right, h+1);
   return h + ll + lr;
 }
int path_length(Tree radice) {
    return path_length_recur(radice, 0);
}
 
//Funzioni di attraversamento
void preorder(Tree radice, void visit(Tree)) {
   if (radice == NULL) return;
   visit(radice);
   preorder(radice->left, visit);
   preorder(radice->right, visit);
}
void inorder(Tree radice, void visit(Tree)) {
   if (radice == NULL) return;
   inorder(radice->left, visit);
   visit(radice);
   inorder(radice->right, visit);
}
void postorder(Tree radice, void visit(Tree)) {
   if (radice == NULL) return;
   postorder(radice->left, visit);
   postorder(radice->right, visit);
   visit(radice);
}

//stampa di un albero
void print_node(Tree nodo)  {    
	cout <<  nodo->dato << " "; 
} 
  
void printnode(char x, int h) {
   for( int i = 0; i < h; i++) cout << "   ";
   cout << x << endl;
 }

void draw(Tree radice, int h) {
   if (radice == NULL) { printnode('*', h); return;}
   draw(radice->right, h +1);
   printnode(radice->dato + 48, h);  //codifica ascii numero 0 = 48
   draw(radice->left, h+1);
 }

int main(int argc, char *argv[]) {
    Tree t1= new Node(5);
    t1->left=Costruisci_Albero(2,t1,NULL,NULL);
    t1->right=Costruisci_Albero(7,t1,NULL,NULL);

    Tree t2= new Node(4);
    t2->left=Costruisci_Albero(6,t2,NULL,NULL);
    t2->right=Costruisci_Albero(9,t2,NULL,NULL);
    t1->right=t2;
    
   	cout << endl<< "Visita pre-ordine albero:" << endl;
    preorder(t1, print_node);
 	cout << endl<< "Visita in-ordine albero:" << endl;   
    inorder(t1, print_node);
	cout << endl<< "Visita post-ordine albero:" << endl;    
    postorder(t1, print_node);
    cout << endl << "numero di nodi presenti:"<<ContaNodi(t1)<< endl;
    cout << endl << "altezza dell'Albero:"<<height(t1)<< endl;
    cout << endl << "lunghezza cammino albero:" << path_length(t1) << endl;
    draw(t1,0);
    system("PAUSE");
    return EXIT_SUCCESS;
}
