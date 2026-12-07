#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

typedef struct n{
	int katsayip1;
	int derecep1;
	int katsayip2;
	int derecep2;
	int katsayip3;
	int derecep3;
	n * next;
}node;

int main(){
	srand(time(NULL));
	
	node * baslangicp1;
	baslangicp1 = (node *) malloc (sizeof(node));
	baslangicp1 -> next = (node *) malloc (sizeof(node));
	node * oynarp1 = baslangicp1 -> next;
	
	node * baslangicp2;
	baslangicp2 = (node *) malloc (sizeof(node));
	baslangicp2 -> next = (node *) malloc (sizeof(node));
	node * oynarp2 = baslangicp2 -> next;
	
	int secim;
	int i, j;
	int p1, p2;	//olsun mu olmasin mi
	int p1sayac, p2sayac;
	
	while(1){        //menu
		
		printf("\n\nMenu:\n1. Polinomlari Rastgele Uret ve Bagli Listeyi Olustur\n2. Listele (Polinomal Sekilde goster)\n3. x Degerine Gore Hesapla\n");
		printf("4. Polinom Derecesine Gore Sil\n5. Polinom Topla\n6. Cikis\nSecim : ");
        scanf("%d", &secim);
		printf("\n");
		
		if(secim == 6){
			printf("Programdan cikis yapildi.");
			break;
		}
		
		if(secim == 1){     				 //SECIM 1
		p1sayac = 0;
		p2sayac = 0;
			for(i = 6; i > -1; i--){
				p1 = rand() % 2;
				if(p1 == 1){
					p1sayac++;
					oynarp1 -> katsayip1 = rand() % 9 + 1;
					oynarp1 -> derecep1 = i;
					oynarp1 -> next = (node *) malloc (sizeof(node));
					oynarp1 = oynarp1 -> next;
				}
			}
			for(j = 6; j > -1; j--){
				p2 = rand() % 2;	
				if(p2 == 1){
					p2sayac++;
					oynarp2 -> katsayip2 = rand() % 9 + 1;
					oynarp2 -> derecep2 = j;
					oynarp2 -> next = (node *) malloc (sizeof(node));
					oynarp2 = oynarp2 -> next;
				}
			}
			oynarp1 -> next = NULL;
			oynarp2 -> next = NULL;
			printf("Polinomlar olusturuldu.");
		}
		
		if(secim == 2){						//SECIM 2
			printf("Polinom 1 : ");
			for(int k = 0; k < p1sayac; k++){
				if(oynarp1 -> derecep1 == 0) printf("%d", oynarp1 -> katsayip1);
				else if(oynarp1 -> derecep1 == 1) printf("%dx", oynarp1 -> katsayip1);
				else if (oynarp1 -> katsayip1 == 1) printf("x%d", oynarp1 -> derecep1);
				else printf("%dx%d", oynarp1 -> katsayip1, oynarp1 -> derecep1);
				if(k != p1sayac - 1) printf(" + ");
				oynarp1 = oynarp1 -> next;		
			}
			
			printf("\n");
			
			printf("Polinom 2 : ");
			for(int k = 0; k < p2sayac; k++){
				if(oynarp2 -> derecep2 == 0) printf("%d", oynarp2 -> katsayip2);
				else if(oynarp2 -> derecep2 == 1) printf("%dx", oynarp2 -> katsayip2);
				else if (oynarp2 -> katsayip2 == 1) printf("x%d", oynarp2 -> derecep2);
				else printf("%dx%d", oynarp2 -> katsayip2, oynarp2 -> derecep2);
				if(k != p2sayac - 1) printf(" + ");
				oynarp2 = oynarp2 -> next;
			}
		}
		
		if(secim == 3){						//SECIM 3
			int x, tempx;
			int degerp1 = 0, degerp2 = 0;
			printf("x degeri giriniz.");
			scanf("%d", &x);
			tempx = x;
			
			//					POLINOM 1
			for(int k = 0; k < p1sayac; k++){
				
				if(oynarp1 -> derecep1 != 1) for(int l = 1; l < oynarp1 -> derecep1; l++) x *= tempx;
				if(oynarp1 -> derecep1 == 0) degerp1 += oynarp1 -> katsayip1;
				else degerp1 += x * (oynarp1 -> katsayip1);
				oynarp1 = oynarp1 -> next;
				x = tempx;
			}
			
			//					POLINOM 2
			for(int k = 0; k < p2sayac; k++){
				if(oynarp2 -> derecep2 != 1) for(int l = 1; l < oynarp2 -> derecep2; l++) x *= tempx;
				if(oynarp2 -> derecep2 == 0) degerp2 += oynarp2 -> katsayip2;
				else degerp2 += x * (oynarp2 -> katsayip2);
				oynarp2 = oynarp2 -> next;
				x = tempx;
			}
			printf("\nPolinom 1 = %d", degerp1);
			printf("\nPolinom 2 = %d", degerp2);
		}
		
		
		
		
		
		if(secim == 4){						//SECIM 4
			int derece, key = 0;
			
			node * silinecek;
			node * baglanacak;
			oynarp1 = baslangicp1;
			oynarp2 = baslangicp2;
			
			printf("Hangi derecenin silinecegini giriniz.");
			scanf("%d", &derece);
			
			while(oynarp1 -> next != NULL){	
				if(derece == oynarp1 -> next -> derecep1){
					key = 1;
					silinecek = oynarp1 -> next;
					baglanacak = silinecek -> next;
					oynarp1 -> next = baglanacak;
					free(silinecek);
				}
				oynarp1 = oynarp1 -> next;
			}
			oynarp1 = NULL;
			oynarp1 = baslangicp1 -> next;
			
			if(key == 0) printf("Bu derece 1. polinomda bulunmuyor");
			
			else{
				printf("Polinom 1 : ");
				while(oynarp1 -> next != NULL){
					if(oynarp1 -> derecep1 == 0) printf("%d", oynarp1 -> katsayip1);
					else if (oynarp1 -> katsayip1 == 1) printf("x%d", oynarp1 -> derecep1);
					else printf("%dx%d", oynarp1 -> katsayip1, oynarp1 -> derecep1);
					if(oynarp1 -> next -> next != NULL) printf(" + ");
					oynarp1 = oynarp1 -> next;		
					p1sayac--;
				}
			}
			
			key = 1;
			printf("\n");
			
			while(oynarp2 -> next != NULL){	
				if(derece == oynarp2 -> next -> derecep2){
					key = 1;
					silinecek = oynarp2 -> next;
					baglanacak = silinecek -> next;
					oynarp2 -> next = baglanacak;
					free(silinecek);
					p2sayac--;
				}
				oynarp2 = oynarp2 -> next;
			}
			
			oynarp2 = NULL;
			oynarp2 = baslangicp2 -> next;
			
			if(key == 0) printf("Bu derece 2. polinomda bulunmuyor");
			
			else{
				printf("Polinom 2 : ");
				while(oynarp2 -> next != NULL){
					if(oynarp2 -> derecep2 == 0) printf("%d", oynarp2 -> katsayip2);
					else if (oynarp2 -> katsayip2 == 1) printf("x%d", oynarp2 -> derecep2);
					else printf("%dx%d", oynarp2 -> katsayip2, oynarp2 -> derecep2);
					if(oynarp2 -> next -> next != NULL) printf(" + ");
					oynarp2 = oynarp2 -> next;		
				}
			}
		}
		
		if(secim == 5){						//SECIM 5
			node * baslangicp3;
			baslangicp3 = (node *) malloc (sizeof(node));
			node * oynarp3 = baslangicp3;
			int p3sayac = 0, cikar = 0;
			
			for(int k = 6; k > -1; k--){	
			
				if(k == oynarp1 -> derecep1 && k == oynarp2 -> derecep2){
					oynarp3 -> katsayip3 = (oynarp1 -> katsayip1) + (oynarp2 -> katsayip2);
					oynarp3 -> derecep3 = k;
					oynarp3 -> next = (node *) malloc (sizeof(node));
					oynarp3 = oynarp3 -> next;
					p3sayac++;
					if(oynarp1 -> next != NULL) oynarp1 = oynarp1 -> next;
					if(oynarp2 -> next != NULL) oynarp2 = oynarp2 -> next;
					
				}
				
				else if(k == oynarp1 -> derecep1 && k != oynarp2 -> derecep2){	
					oynarp3 -> katsayip3 = oynarp1 -> katsayip1;
					oynarp3 -> derecep3 = k;
					oynarp3 -> next = (node *) malloc (sizeof(node));
					oynarp3 = oynarp3 -> next;
					p3sayac++;
					if(oynarp1 -> next != NULL) oynarp1 = oynarp1 -> next;
				}
				
				else if(k == oynarp2 -> derecep2 && k != oynarp1 -> derecep1){	
					oynarp3 -> katsayip3 = oynarp2 -> katsayip2;
					oynarp3 -> derecep3 = k;
					oynarp3 -> next = (node *) malloc (sizeof(node));
					oynarp3 = oynarp3 -> next;
					p3sayac++;
					if(oynarp2 -> next != NULL) oynarp2 = oynarp2 -> next;	
				}
			}
			oynarp3 = baslangicp3;
			printf("Polinom 3 : ");
			
			for(int k = 0; k < p3sayac; k++){
				if (oynarp3 -> derecep3 == 0) printf("%d", oynarp3 -> katsayip3);
				else if(oynarp3 -> derecep3 == 1) printf("%dx", oynarp3 -> katsayip3);
				else if(oynarp3 -> katsayip3 == 1) printf("x%d", oynarp3 -> derecep3);
				else printf("%dx%d", oynarp3 -> katsayip3, oynarp3 -> derecep3);
				if(k != p3sayac - 1) printf(" + ");
				oynarp3 = oynarp3 -> next;
			}
		}
		oynarp1 = baslangicp1 -> next;
		oynarp2 = baslangicp2 -> next;
	} //while
	
	return 0;
}
