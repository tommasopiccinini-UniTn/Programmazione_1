#include <iostream>
#include <stdlib.h>
using namespace std;
typedef struct Tdato{
  int val;
  Tdato(){val=0;}
  Tdato(int d){val=d;}
  void stampa()const{ cout <<val;}      
} Tdato;
typedef struct Tnodo{
  Tdato dato;
  Tnodo* DX;
  Tnodo* SX;
  Tnodo(){DX=NULL, SX=NULL;}
  Tnodo(Tdato d, Tnodo* sx, Tnodo* dx){ dato=d; SX=sx; DX=dx; }
  void stampa()const{ dato.stampa();}        
} Tnodo;
typedef Tnodo* Tree;

Tree costruisci(Tdato d, Tree sx, Tree dx) {
  Tree radice;   
  radice = new Tnodo(d, sx, dx);  //C++
  //radice = (Tnodo*)malloc(sizeof(Tnodo));  //C
  //radice->dato = d;  radice->SX = sx;  radice->DX = dx; 
  return radice;  
}
void preordine(Tree radice) {
   if (!(radice==NULL))   {
      radice->stampa(); cout << ", ";                  
      preordine(radice->SX);
      preordine(radice->DX);
   }  
}
void inordine(Tree radice) {
  if (!(radice==NULL))  {
    inordine(radice->SX);
    radice->stampa(); cout << ", ";   
    inordine(radice->DX);
  }   
}
void postordine(Tree radice) {
  if (!(radice==NULL))  
  {
    postordine(radice->SX);
    postordine(radice->DX);
    radice->stampa(); cout << ", ";   
  }   
}
int ContaNodi(Tree radice) {
 if (radice==NULL){
   return 0;
 } else { 
   return (1 + ContaNodi(radice->SX) + ContaNodi(radice->DX)); 
 }   
}
int ContaFoglie(Tree radice) {
   if (radice==NULL)
    { return 0; }
   if ( (radice->SX==NULL) && (radice->DX==NULL) )
    { return 1; } 
   else
    { return (ContaFoglie(radice->SX)+ContaFoglie(radice->DX)); } 
}    

int Altezza(Tree radice) {
 int AltSX=0, AltDX=0;
 if (radice==NULL) { 
   return -1; 
 } else {
   AltSX=Altezza(radice->SX);
   AltDX=Altezza(radice->DX);
   if (AltSX>AltDX)
    { return (1+AltSX); }
   else
    { return (1+AltDX); } 
 }
}

void Stampa(Tree radice, int h) { 
  int i;
  if (radice==NULL)
  {
    for(i=0; i<h; i++) {cout << " ";}
    cout << "*" << endl;
    return;
  }
  Stampa(radice->DX, h+1);
  for (i=0; i<h; i++) {cout << " ";}
  radice->stampa(); cout << endl;
  Stampa(radice->SX, h+1);
}

bool Ricerca(Tree radice, Tdato x) {
	if (radice==NULL) {return false;} 
	if (radice->dato.val==x.val) {
		return true;
	} else { 
		return ( Ricerca(radice->SX,x) || Ricerca(radice->DX,x) );  
	}   
}

Tree ins_ord(Tree radice, Tdato x) {
	if (radice==NULL) {
	radice = new Tnodo(x,NULL,NULL);
		//radice->dato=x;  radice->SX=NULL;  radice->DX=NULL;
		return radice;                  
	} else {
		if (x.val<radice->dato.val) { 
			radice->SX = ins_ord(radice->SX,x); return radice;
		} else { 
			radice->DX = ins_ord(radice->DX,x); return radice;
		}    
	}
}

bool RicercaBin(Tree radice, Tdato x) {
	if (radice==NULL) {return false;}
	if (radice->dato.val == x.val) {
		return true;
	} else {
		if (radice->dato.val > x.val) { 
			return RicercaBin(radice->SX,x); 
		} else { 
			return RicercaBin(radice->DX,x); 
		}   
	}
}

bool PerfBil(Tree radice){
	if (radice==NULL) { return true; }    
	if ( (radice->SX==NULL) && (radice->DX==NULL) ) { 
		return true;
	} else {
	 	if ( (radice->SX!=NULL) && (radice->DX!=NULL) ) { 
			return (PerfBil(radice->SX) && PerfBil(radice->DX)); 
		} else { 
			return false; 
		} 
	}  
}

int main(int argc, char *argv[]) {
 //Albero NON ordinato====================
  Tree t1,t2,t3,t4,t;
  t1 = costruisci(Tdato(2), NULL, NULL);
  t2 = costruisci(Tdato(1), NULL, NULL);
  t3 = costruisci(Tdato(7), t1, t2);
  t1 = costruisci(Tdato(4), NULL, NULL);
  t2 = costruisci(Tdato(9), NULL, NULL);
  t4 = costruisci(Tdato(3), t1, t2);
  t = costruisci (Tdato(5), t3, t4);
  preordine(t); cout << endl;
  inordine(t); cout << endl;
  postordine(t); cout << endl;
  cout << "numero nodi=" << ContaNodi(t) << endl;
  cout << "numero foglie=" << ContaFoglie(t) << endl;
  cout << "altezza=" << Altezza(t) << endl;
  Stampa(t,0);
  cout << "cerca il numero 3:";
  if (Ricerca(t,Tdato(8))) { 
      cout << "TROVATO"<< endl;
  } else {
     cout << "NON TROVATO"<< endl; 
  }
  //Albero ordinato================================
  Tree ord;
  int x;
  ord = NULL;
  do {
    cout << "insert valore (0 per finire)=";
    cin >> x; 
    if (x!=0) { ord = ins_ord(ord, x); } 
  } while(x!=0);
  Stampa(ord,0);
  inordine(ord); cout << endl;
  cout << "albero bilanciato?" << PerfBil(ord) << endl;

  system("PAUSE");	
  return 0;
}
