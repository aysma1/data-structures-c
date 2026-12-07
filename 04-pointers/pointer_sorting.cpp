#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>



void KucuktenBuyugeSirala(int N, char dizi3[][2], char harf[]){
	
	char kelime[36][2];
	int a = 0, b = 0;
	
	for(int i = 0; i < 36; i++){
		kelime[i][0] = *(harf + a);
		kelime[i][1] = *(harf + b);
		b++;
		
		if((i + 1) % 6 == 0 && i != 0){
			a++;
			b = 0;
		}	
	}
	
	for(int i = 0; i < 36; i++){
		for(int j = 0; j < N * 2; j++){
			
			if(kelime[i][0] == dizi3[j][0] && kelime[i][1] == dizi3[j][1]) {
				printf("%c%c  ", kelime[i][0], kelime[i][1]);
			}
		}
	}
	
	
}



void BuyuktenKucugeSirala(int N, char dizi3[][2], char harf[]){
	
	char kelime[36][2];
	int a = 0, b = 0;
	
	for(int i = 0; i < 36; i++){
		kelime[i][0] = *(harf + a);
		kelime[i][1] = *(harf + b);
		b++;
		
		if((i + 1) % 6 == 0 && i != 0){
			a++;
			b = 0;
		}	
	}
	
	for(int i = 35; i > -1; i--){
		for(int j = 0; j < N * 2; j++){
			
			if(kelime[i][0] == dizi3[j][0] && kelime[i][1] == dizi3[j][1]) {
				printf("%c%c  ", kelime[i][0], kelime[i][1]);
			}
		}
	}
	
	
}






void DiziOlustur(int N, char dizi[][2], char harf[]){
	
	int index = 0;
	
	for(int i = 0; i < N; i++){
		
		index = rand() % 6;
		dizi[i][0] = *(harf + index);
		index = rand() % 6;
		dizi[i][1] = *(harf + index);
		
		printf("%c%c  ", dizi[i][0], dizi[i][1]);
	}
	
}

void Kontrol(int N, char dizi3[][2], char harf[]){
	
	printf("\n");
	int index = 0;
	
	for(int i = 0; i < N * 2; i++){
		for(int j = 1; j < N * 2; j++){
			
			if((i != j) && (dizi3[i][0] == dizi3[j][0]) && (dizi3[i][1] == dizi3[j][1])){
				
				printf("\nDegisti : ");
				printf("%c%c --> ", dizi3[i][0], dizi3[i][1]);
				
				index = rand() % 6;
				dizi3[i][0] = *(harf + index);
				index = rand() % 6;
				dizi3[i][1] = *(harf + index);
				
				printf("%c%c\n\nEn bastan bakiliyor...\n", dizi3[i][0], dizi3[i][1]);
				j--;
				/*
				for(int j = 0; j < N * 2; j++){
					printf("%c%c ", dizi3[j][0], dizi3[j][1]);
				}
				*/
				
			}		
		}
	}
	/*
	for(int i = 0; i < N * 2; i++){
		printf("%c%c ", dizi3[i][0], dizi3[i][1]);
	}
	*/
}

void Birlestir(int N, char dizi1[][2], char dizi2[][2], char dizi3[][2]){
	
	int i = 0;
	char *p1 = &dizi1[0][0];
	char *p2 = &dizi2[0][0];
	
	for(i = 0; i < N; i++){
		dizi3[i][0] = *p1;
		p1++;
		dizi3[i][1] = *p1;
		p1++;
		//printf("\n*p3 = %c%c *p1 =%c%c", dizi3[i][0], dizi3[i][1], *(p1 - 2), *(p1 - 1));
	}
	
	for(int j = 0; j < N; j++){
		dizi3[i][0] = *p2;
		*p2++;
		dizi3[i][1] = *p2;
		p2++;
		//printf("\n*p3 = %c%c *p2 =%c%c", dizi3[i][0], dizi3[i][1], *(p2 - 2), *(p2 - 1));
		i++;
	}
}



int main(){
	
	srand(time(NULL));
	
	int N, secim;
	
	printf("Dizide kac tane sayi olsun? ");
	scanf("%d", &N);
	
	char harf[6] = {'A','B','C','D','E','F'};
	char dizi1[N][2], dizi2[N][2];
	char dizi3[N * 2][2];
	
	printf("\n1. Dizi :\t\t");
	DiziOlustur(N, dizi1, harf);
	printf("\n2. Dizi :\t\t");             //dizileri olusturma ve birlestirme
	DiziOlustur(N, dizi2, harf);
	Birlestir(N, dizi1, dizi2, dizi3);
	
	printf("\nBirlesmis dizi :\t");
	
	for(int i = 0; i < N * 2; i++){
		printf("%c%c  ", dizi3[i][0], dizi3[i][1]);
	}
	
	Kontrol(N, dizi3, harf);               //kontrol etme

	printf("\n\nKontrol edilmis dizi :\t");
	
	for(int i = 0; i < N * 2; i++){
		printf("%c%c  ", dizi3[i][0], dizi3[i][1]);
	}
	
	
	while(1){        //menu
		
		printf("\n\nMenu:\n1. Kucukten buyuge sirala\n2. Buyukten kucuge sirala\n3. Yeni dizi olustur\n0. Cikis\nSecim: ");
        scanf("%d", &secim);
		
		printf("\n\n");
		
		if(secim == 0){
			printf("Programdan cikis yapildi.");
			break;
		}
		
		
		if(secim == 1){
			printf("Kucukten buyuge siralanmis hali : ");
			KucuktenBuyugeSirala(N, dizi3, harf);
		}
		
		
		if(secim == 2){
			printf("Buyukten kucuge siralanmis hali : ");
			BuyuktenKucugeSirala(N, dizi3, harf);
		}
		
		
		if(secim == 3){
			
			printf("\nKac tane sayi ?");
			scanf("%d", &N);
			printf("\nYeniden olusturuluyor...\n");
			
			printf("\n1. Dizi :\t\t");
			DiziOlustur(N, dizi1, harf);
			printf("\n2. Dizi :\t\t");             //dizileri olusturma ve birlestirme
			DiziOlustur(N, dizi2, harf);
			Birlestir(N, dizi1, dizi2, dizi3);
			
			printf("\nBirlesmis dizi :\t");
			
			for(int i = 0; i < N * 2; i++){
				printf("%c%c  ", dizi3[i][0], dizi3[i][1]);
			}
			
			Kontrol(N, dizi3, harf);               //kontrol etme
		
			printf("\n\nKontrol edilmis dizi :\t");
			
			for(int i = 0; i < N * 2; i++){
				printf("%c%c  ", dizi3[i][0], dizi3[i][1]);
			}
			
		}
		
	}
	
	
	return 0;
}


