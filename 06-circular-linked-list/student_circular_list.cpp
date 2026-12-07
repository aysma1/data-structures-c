#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int on, vize, final, rakam;
char isim[10];
float ort;
int key = 0;

typedef struct n{
	int on, vize, final, rakam;
	float ort;
	char isim[20];
	
	n * next;
	n * before;
}node;

void dosyadanal(node *r, int N){
	
	FILE *dosya = fopen ("Ogrenci.txt","r");
	fscanf(dosya, "%d", &on);
	fscanf(dosya, "%s", &isim);
	fscanf(dosya, "%d", &vize);
	fscanf(dosya, "%d", &final);
	
	ort = (float)((vize * 40) + (final * 60)) / 100;
	
	if(ort > 75) rakam = 4;
	else if(ort > 50.0) rakam = 3;
	else if(ort > 25.0) rakam = 2;
	else rakam = 1;
	
	r -> on = on;
	strcpy(r -> isim, isim);
	r -> vize = vize;
	r -> final = final;
	r -> ort = ort;
	r -> rakam = rakam;
	printf("\ng");
	printf("aldigim veriler: %d\t%s\t%d\t%d\t%.1f\t%d\n", r -> on, r -> isim, r -> vize, r -> final, ort, r -> rakam);
}
/*	
	while (! feof (dosya)){
		printf("d");
		fscanf(dosya, "%d", &on);
		fscanf(dosya, "%s", &isim[0]);
		fscanf(dosya, "%d", &vize);
		fscanf(dosya, "%d", &final);
		
		//ort = 
		
		
		ort = (float)((vize * 40) + (final * 60)) / 100;
		if(ort > 75) rakam = 4;
		else if(ort > 50.0) rakam = 3;
		else if(ort > 25.0) rakam = 2;
		else rakam = 1;
		
		
		while( r -> next != NULL){
			printf("i = %d\n", i);
			i++;
			if(ort > r -> ort && ort < r -> next -> ort){
				
				int temp;
				char tempi[15];
				
				temp = r -> on;
				r -> on = on;
				r -> next -> on = temp;
				
				strcpy(tempi, r -> isim);
				strcpy(r -> isim, isim);
				strcpy(r -> next -> isim, isim);
				
				temp = r -> vize;
				r -> vize = vize;
				r -> next -> vize = temp;
				
				
				temp = r -> final;
				r -> final = final;
				r -> next -> final = temp;
				
				temp = r -> rakam;
				r -> rakam = rakam;
				r -> next -> rakam = temp;
				
				key = 1;
			}
			
		}
			if(key = 0){
				r = r -> next;
				r -> on = on;
				strcpy(r -> isim, isim);
				r -> vize = vize;
				r -> final = final;
				r -> ort = ort;
				r -> rakam = rakam;
			}
			
		
		/*
		if(ort > 75) rakam = 4;
		else if(ort > 50.0) rakam = 3;
		else if(ort > 25.0) rakam = 2;
		else rakam = 1;
		
		r -> on = on;
		strcpy(r -> isim, isim);
		r -> vize = vize;
		r -> final = final;
		r -> rakam = rakam;
		i++;
		printf("%d\t%s\t%d\t%d\t%.1f\t%d\n", r -> on, r -> isim, r -> vize, r -> final, ort, r -> rakam);
	}
		*/
	


void sirala(node *r, int N){
	if(r == NULL) return;
	dosyadanal(r, N);
	
	while(r -> next != NULL){
		
		if(r == NULL){
			r -> on = on;
			strcpy(r -> isim, isim);
			r -> vize = vize;
			r -> final = final;
			r -> rakam = rakam;
			r -> next = (node *) malloc (sizeof(node));
			r -> next = NULL;
		}
		
		if(ort > r -> ort && ort < r -> next -> ort){
			
			int temp;
			char tempi[15];
			
			temp = r -> on;
			r -> on = on;
			r -> next -> on = temp;
			
			strcpy(tempi, r -> isim);
			strcpy(r -> isim, isim);
			strcpy(r -> next -> isim, isim);
			
			temp = r -> vize;
			r -> vize = vize;
			r -> next -> vize = temp;
			
			
			temp = r -> final;
			r -> final = final;
			r -> next -> final = temp;
			
			temp = r -> rakam;
			r -> rakam = rakam;
			r -> next -> rakam = temp;
			
			key = 1;
		}
		
		
		
	}

	if(key = 0){
		r = r -> next;
		r -> on = on;
		strcpy(r -> isim, isim);
		r -> vize = vize;
		r -> final = final;
		r -> ort = ort;
		r -> rakam = rakam;
	}
	
	return sirala(r, N);
}







int main(){
	
	int N = 10;
	
	node * root = (node *) malloc (sizeof(node));
	root -> next = (node *) malloc (sizeof(node));
	node * iter = root;
//	root -> next = NULL;
	
	
	for(int i = 0; i < N; i++){
		iter = (node *) malloc (sizeof(node));
		iter -> next;
	}
	iter -> next = NULL;
	iter = root;
	sirala(iter, N);
	return 0;
}
