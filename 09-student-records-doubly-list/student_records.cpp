#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int num;
    char ad[20];
    char soyad[20];
    int sinif;
    float ort;
    struct Node* sonraki;
    struct Node* onceki;    
} Node;

Node* head = NULL;

Node* ekle(Node *head, int num, char* ad, char* soyad, int sinif, float ort){
	
	Node* yeni = (Node*)malloc(sizeof(Node));
    yeni->num = num;
    strcpy(yeni->ad, ad);
    strcpy(yeni->soyad, soyad);
    yeni->sinif = sinif;
    yeni->ort = ort;
    
    
    if (head == NULL) {
        yeni->sonraki = yeni;
        yeni->onceki = yeni;
        return yeni;
    }
    
    Node* iter = head;
    
    do {
        if (iter->num > num || (iter->num == num && strcmp(iter->soyad, soyad) > 0) || (iter->num == num && strcmp(iter->soyad, soyad) == 0 && strcmp(iter->ad, ad) > 0)) {
            
           	yeni->sonraki = iter;
            yeni->onceki = iter->onceki;
            iter->onceki->sonraki = yeni;
            iter->onceki = yeni;
            
            if (iter == head && yeni->num < head->num) {
                return yeni;
            }
            return head;
        }
		iter = iter->sonraki;
    } 
	while (iter != head);

    yeni->sonraki = head;
    yeni->onceki = head->onceki;
    head->onceki->sonraki = yeni;
    head->onceki = yeni;
	
    return head;
}
	
void listeyiYazdir(Node* head) {
	

    if (head == NULL) {
        printf("Liste boş.\n");
        return;
    }

    Node* iter = head;
    printf("Numara: %d,\tAd: %s,\tSoyad: %s,\tSinif: %d,\tOrtalama: %.2f\n",iter->num, iter->ad, iter->soyad, iter->sinif, iter->ort);
    iter = iter->sonraki;   
    
	while (iter != head) {
        printf("Numara: %d,\tAd: %s,\tSoyad: %s,\tSinif: %d,\tOrtalama: %.2f\n",iter->num, iter->ad, iter->soyad, iter->sinif, iter->ort);
    	iter = iter->sonraki;
    } 
}

Node* sil(Node* head){

	int num;
	char ad[20], soyad[20];
	
	printf("\nSilmek istediginiz ogrenci numarasi ");
    scanf("%d", &num);
    
    printf("Silmek istediginiz ogrenci adi ");
    scanf("%s", ad);
    
    printf("Silmek istediginiz ogrenci soyadi ");
    scanf("%s", soyad);
    
    Node* silinecek = NULL;
    Node* iter = head;
    
    
	while(iter->sonraki != head){
    	if (num == iter->num && strcmp(ad, iter->ad) == 0 && strcmp(soyad, iter->soyad) == 0) {
            silinecek = iter;
            break;
        }
        iter = iter->sonraki;
	}
	
	if (silinecek == NULL) {
        printf("\nSilinecek ogrenci bulunamadi.\n\n");
        return head;
    }
	if(silinecek == head){
		head->onceki->sonraki = head->sonraki;
            head->sonraki->onceki = head->onceki;
            Node* temp = head;
            head = head->sonraki;
	}
	else{
    	silinecek->onceki->sonraki = silinecek->sonraki;
    	silinecek->sonraki->onceki = silinecek->onceki;
	}
    free(silinecek);
	printf("\n");
}

void ara(Node* head, int arama) {
	
	printf("\n");
    Node* iter = head;
    int bulundu = 0;

    do {
        if (iter->num == arama) {
            bulundu = 1;
            printf("Numara: %d,\tAd: %s,\tSoyad: %s,\tSinif: %d,\tOrtalama: %.2f\t",iter->num, iter->ad, iter->soyad, iter->sinif, iter->ort);
        	if(iter->ort > 3.00) printf("Basarili\n");
        	else printf("Basarisiz\n");
        }
        iter = iter->sonraki;
    } while (iter != head);

	
    if (!bulundu) {
        printf("\nOgrenci mevcut degil.\n");
    }
}

void sirala(Node* head){
	
	if (head == NULL) return;

    Node* yeni = head;
    do {
        Node* temp = yeni->sonraki;
        while (temp != head) {
            if (strcmp(yeni->soyad, temp->soyad) > 0 || (strcmp(yeni->soyad, temp->soyad) == 0 && strcmp(yeni->ad, temp->ad) > 0)) {
                
                int tempNum = yeni->num;
                char tempAd[20], tempSoyad[20];
                strcpy(tempAd, yeni->ad);
                strcpy(tempSoyad, yeni->soyad);
                int tempSinif = yeni->sinif;
                float tempOrt = yeni->ort;

                yeni->num = temp->num;
                strcpy(yeni->ad, temp->ad);
                strcpy(yeni->soyad, temp->soyad);
                yeni->sinif = temp->sinif;
                yeni->ort = temp->ort;

                temp->num = tempNum;
                strcpy(temp->ad, tempAd);
                strcpy(temp->soyad, tempSoyad);
                temp->sinif = tempSinif;
                temp->ort = tempOrt;
            }
            temp = temp->sonraki;
        }
        yeni = yeni->sonraki;
    } while (yeni != head);
    
    Node* iter = head;
    printf("%s\t%s\tSinif: %d\tOrtalama: %.2f\n", iter->ad, iter->soyad, iter->sinif, iter->ort);
    iter = iter->sonraki;   
    
	while (iter != head) {
        printf("%s\t%s\tSinif: %d\tOrtalama: %.2f\n", iter->ad, iter->soyad, iter->sinif, iter->ort);
    	iter = iter->sonraki;
    } 
    
}

void sinifbilgisi(Node* head){
	
	int sayac = 0;
	float ortToplam, ortOrt;
	
	Node* iter = head;
	
	do{
		sayac++;
		ortToplam += iter->ort;
		iter = iter->sonraki;
	}while(iter != head);
	
	ortOrt = ortToplam / sayac;
	printf("\n1. Toplam ogrenci = %d\n2. Toplam Ortalama = %.2f\n3. Ortalama ortalamasi = %.2f\n", sayac, ortToplam, ortOrt);
	
}

void grupbilgisi(Node* head){
	
	Node* iter = head;
	int ogrenci[10] = {0};
	float ort[10] = {0.0}, max[10] = {-1}, min[10];
	for (int i = 0; i < 10; i++) {
        min[i] = 15;
    }
	do{
		int sinif = iter->sinif;
		ogrenci[sinif]++;
		ort[sinif] += iter->ort;
		
		if(iter->ort > max[sinif]){
			max[sinif] = iter->ort;
		}
		if(iter->ort < min[sinif]){
			min[sinif] = iter->ort;
		}
		iter = iter->sonraki;
	}while(iter != head);
	
	for (int i = 1; i < 10; i++) {
        if (ogrenci[i] > 0) {
            printf("\n%d. Sinif:\n", i);
            printf("Toplam ogrenci sayisi: %d\n", ogrenci[i]);
            printf("Toplam ortalama: %.2f\n", ort[i] / ogrenci[i]);
            printf("Maksimum ortalama: %.2f\n", max[i]);
            printf("Minimum ortalama: %.2f\n", min[i]);
        }
    }
	
}

int main() {
    
    FILE* dosya = fopen("KAYIT.txt", "r");
    if(!dosya) {
		printf("Dosya acilamadi");
    	return 1;
	}
    
    int num, sinif, secim;
    char ad[20], soyad[20];
    float ort;
    
	char baslik[100];
    fgets(baslik, sizeof(baslik), dosya);
    
    while(1){
    	
    	printf("\nMenu:\n1) Ekleme\n2) Silme\n3) Arama\n4) Siralama\n5) Sinif Bilgisi\n6) Grup Bilgisi\n\nSecim yapiniz.");
    	scanf("%d", &secim);
    	
    	if(secim == 1){
    		while (fscanf(dosya, "%d %s %s %d %f", &num, ad, soyad, &sinif, &ort) != EOF) {
       			head = ekle(head, num, ad, soyad, sinif, ort);
    		}
    
		    printf("\nListe:\n");
		    listeyiYazdir(head);
		}
		
		if(secim == 2){
		    sil(head);
		    printf("\nListe:\n");
		    listeyiYazdir(head);
		}
		
		if(secim == 3){
    		int arama;
	    	printf("\nAramak istediginiz ogrenci numarasini giriniz: ");
	    	scanf("%d", &arama);
	    	ara(head, arama);
		}
		
		if(secim == 4){
    		sirala(head);
		}
		
		if(secim == 5){
			sinifbilgisi(head);
		}
		
		if(secim == 6){
			grupbilgisi(head);
		}
	}
    
    return 0;
}

