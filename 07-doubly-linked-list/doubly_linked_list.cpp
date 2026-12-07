#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct node {
    int x;
    struct node *next;
    struct node *before;
} node;

void listele(node * iter, int N, node * last){
	
    while (iter -> next != NULL) {
        printf("%d\t", iter -> x);
        iter = iter -> next;
    }
    
    printf("%d\t", iter -> x);
    last = iter;
    //printf("a %d", last -> x);
	printf("\n\n");
    /*
	for (int i = 0; i < N; i++) {
        printf("%d\t", iter -> x);
        iter = iter -> before;
    }
    printf("\n\n");
    */
}

void YeniListeOlusturVeListele(node * iter, int N, node * root){
    
    int key = 0, a = 0;
    for (int i = 0; i < N; i++) {
        key = 1;
        while (key) {
            key = 0;
            a = rand() % N + 1;
            node * temp = root -> next;
            while (temp != NULL) {
                if (a == temp -> x) {
                    key = 1;
                    break;
                }
                temp = temp -> next;
            }
        }
        iter -> next = (node *) malloc (sizeof(node));
        iter -> next->before = iter;
        iter = iter -> next;
        iter -> x = a;
        iter -> next = NULL;
    }
}

void SaymaIslemiYap(node * root, int N){
    node * iter = root->next;
    node * last = root;

    while (last->next != NULL) {
        last = last->next;
    }

    node * temp1 = iter;
    node * temp2 = last;
    
    int toplam = iter -> x - last -> x;
    int kucuk = toplam;
	
	for(int i = 0; i < N; i++){
		if(last -> x == iter -> x){
			last = last -> next;
			break;
		}
		if(toplam < 0){
			iter = iter -> next;
			if(kucuk > -toplam) kucuk = -toplam;
			toplam += iter -> x;
		}
		else if (toplam > 0){
			last = last -> before;
			if(kucuk > toplam) kucuk = toplam;
			toplam -= last -> x;
		}
		else if(toplam == 0){
			kucuk = toplam;
			//printf("En kucuk toplam = %d\n", kucuk);
			break;
		}	
	}
	
	if(kucuk < 0) kucuk = -kucuk;
	
	while(temp1 -> x != iter -> next -> x) {
		printf("%d ", temp1 -> x);
		if(temp1 -> next -> x != iter -> next -> x) printf("+ ");
		temp1 = temp1 -> next;
	}
	printf("- ( ");
	while(temp2 -> x != last -> before -> x){
		printf("%d ", temp2 -> x);
		if(temp2 -> before -> x != last -> before -> x) printf("+ ");
		temp2 = temp2 -> before;
	}
	printf(")");
	printf("\nEn kucuk = %d\n\n", kucuk);
}


void DugumEkleyerekFarkiEsitle(){
}


void DugumCikararakFarkiEsitle(){
}

int main() {
    srand(time(NULL));
	
    node * root = (node *) malloc (sizeof(node));
    root -> next = NULL;
    node * iter = root;
    node * last;
    
    while(1){
    	int N;
        int secim;
        printf("\n1) Yeni Liste Olustur ve Goruntule\n2) Sayma Islemi Yap\n3) Dugum Ekleyerek Farki Esitle\n4) Dugum Cikararak Farki Esitle\n0) Cikis\n\nSecim = ");
        scanf("%d", &secim);
        
        if(secim == 0){
            printf("Cikildi.");
            break;
        }
        
        if(secim == 1){
            N = rand() % 5 + 5;
            printf("\nN = %d\n\nListe:\t", N);
            YeniListeOlusturVeListele(iter, N, root);
            iter = root -> next;
            listele(iter, N, last);
            iter = root -> next;
        }
        
        if(secim == 2){
            SaymaIslemiYap(root, N);
        }
        
        if(secim == 3){
        	DugumEkleyerekFarkiEsitle();
		}
		
		if(secim == 4){
			DugumCikararakFarkiEsitle();
		}
    }
    
    return 0;
}

