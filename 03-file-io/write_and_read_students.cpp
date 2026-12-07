#include <stdio.h>
#include <stdlib.h>
#include <time.h>


int main() {
	
	srand (time(NULL));
	FILE *dosya = fopen("ogrenciler.txt","w");
	
	int N;
	printf("Kac tane isim yazilacagini girin.");
	scanf("%d", &N);
	
	char isim[N][20];
	int sayi[N];
	
	for(int i = 0; i < N; i++){
		printf("%d. isim ", i + 1);
		scanf(" %[^\n]s", &isim[i]);
		sayi[i] = rand() % 9 + 2;
	}
	printf ("\n");
	for(int i = 0; i < N; i++){
		printf ("<- %s -> %d\n", isim[i], sayi[i]);
		fprintf (dosya, "<- %s -> %d\n", isim[i], sayi[i]);
	}
	
	fclose(dosya);
	
	
	
	
	/*
	char ism[100];
	char bos[20];
	int i = 0, satir = 0, j = 0;
	int tutan[N];
	char mat[N][20];
	int index = 0;
	
	for(index = 0; index < N; index++){
		fseek(dosya, 3, SEEK_CUR);
		printf("\n..konum g = %d\t%d\n", ftell(dosya), index);
	
	
		while(! feof(dosya)){
			ism[satir] = getc(dosya);
			
			
			if(ism[satir] == '-') {
				bos[i] = getc(dosya);
				fscanf(dosya, "%d", &tutan[i]);
				printf ("tutan = %d ", tutan[i]);
				i++;
				//ism[satir] = ' ';
				
				
				while(ism[j] == ' '){
					mat[index][j] = ism[j];
					j++;
				}
				j = 0;
				break;
			}
			
			
			printf ("%c ", ism[satir]);
			satir++;
		}
	}
		
	printf("\nkonum g = %d\n", ftell(dosya));	
	
	for(int k = 0; k < N; k++){
		for(int l = 0; l < 20; l++){
			printf("%c.", mat[k][l]);
		}
		printf("\n");
	}
	
		/*

	int ism[]
	
	while(! feof(dosya)){
		
			ism[satir] = getc(dosya);
		
			if(ism[satir] == '-') {
				bos[i] = getc(dosya);
				fscanf(dosya, "%d", &tutan[i]);
				printf ("tutan = %d ", tutan[i]);
				i++;
				ism[satir] = ' ';
				break;
			}
			
			
			printf ("%c ", ism[satir]);
			satir++;
		}
	
		
		
		
	fseek(dosya, 3, SEEK_CUR);
	printf("\n..konum g = %d\t%d\n", ftell(dosya), index);


	while(! feof(dosya)){
		ism[satir] = getc(dosya);
		
		
		if(ism[satir] == '-') {
			bos[i] = getc(dosya);
			fscanf(dosya, "%d", &tutan[i]);
			printf ("tutan = %d ", tutan[i]);
			i++;
			//ism[satir] = ' ';
			
			break;
		}
		
		
		printf ("%c ", ism[satir]);
		satir++;
	}
	
	printf("\nkonum g = %d\n", ftell(dosya));	
	
	*/
	
	char ism[100];
	char bos[20];
	int i = 0, satir = 0, index = 0;
	int tutan[N];
	
	dosya = fopen("ogrenciler.txt","r");

	fseek(dosya, 3, SEEK_CUR);
	
		while(! feof(dosya)){
			ism[satir] = getc(dosya);
			
			
			if(ism[satir] == '-') {
				bos[i] = getc(dosya);
				fscanf(dosya, "%d", &tutan[i]);
				printf ("tutan = %d ", tutan[i]);
				//ism[satir] = ' ';
				i++;
				if(i == N) break;
			}
			
			
			printf ("%c ", ism[satir]);
			satir++;
		}
	
	for(int i = 1; i < N; i++){
		fseek(dosya, 3, SEEK_CUR);

		if(satir == tutan[i - 1]){
		
	
		while(! feof(dosya)){
			ism[index] = getc(dosya);
			
			
			if(ism[index] == '>') {
				bos[i] = getc(dosya);
				fscanf(dosya, "%d", &tutan[i]);
				printf ("tutan = %d ", tutan[i]);
				//ism[satir] = ' ';
				i++;
				break;
			}	
			index++;
			printf ("%c ", ism[satir]);
		}
		
		printf("\nkonum g = %d\n", ftell(dosya));	
		bos[i] = getc(dosya);
		}
		satir++;
		i--;
	}
	
	
	/*
	
	Her - geldiginde satiri arttiriyorum cunku oldugu yerin 3. harfinden basliyor en sonda da diger satira gecsin diye bos dizisine atiyorum ki bazi 
	harfleri diger satira gecmis olayim.
	
	satiri tuttugum sayiya kadar arttirmayi dusundum orda sonsuz donguye girdi.
	
	benim aklima baska bisi gelmiyor hocam kolay gelsin
	*/
	return 0;
}
