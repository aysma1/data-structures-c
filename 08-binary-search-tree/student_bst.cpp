#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct n {
    int on, vize, final;
    float ort;
    char isim[20];
    struct n *left; // kucukse sola
    struct n *right; // buyukse saga
} node;

node* yerlestir(node* iter, int on, char isim[], int vize, int final) {
    
	if (iter == NULL) {
    	node* yeni = (node*)malloc(sizeof(node));
	    yeni -> on = on;
	    strcpy(yeni -> isim, isim);
	    yeni -> vize = vize;
	    yeni -> final = final;
	    yeni -> ort = ((vize * 4) + (final * 6)) / 10.0;
	    yeni -> left = NULL;
	    yeni -> right = NULL;
	    return yeni;
	}
	float ort = ((vize * 4) + (final * 6)) / 10.0;
	
	if (ort < iter -> ort) {
        iter -> left = yerlestir(iter -> left, on, isim, vize, final);
    } 
	else if (ort > iter -> ort) {
        iter -> right = yerlestir(iter -> right, on, isim, vize, final);
    }
    
	return iter;
}
void BKListele(node* root) { //buyukten kucuge
    if (root != NULL) {
        BKListele(root -> right);
        printf("%d\t%s\t%d\t%d\t%.2f\n", root -> on, root -> isim, root -> vize, root -> final, root -> ort);
        BKListele(root -> left);
    }
}

void KBListele(node* root) { //kucukten buyuge
    if (root != NULL) {
        KBListele(root -> left);
        printf("%d\t%s\t%d\t%d\t%.2f\n", root -> on, root -> isim, root -> vize, root -> final, root -> ort);
        KBListele(root -> right);
    }
}

void guncelle(node* root, int num, int *key) {
    if (root == NULL) return;
    if (root -> on == num) {
        char ad[20];
        printf("Yerine gececek ismi secin: ");
        scanf("%s", ad);
        strcpy(root -> isim, ad);
    	*key = 1;
        return;
    }
    guncelle(root -> left, num, key);
    guncelle(root -> right, num, key);
}

void agaclariBirlestir(node* agac1, node* agac2) {
    
	if (agac2 == NULL) return;
    
    agac1 = yerlestir(agac1, agac2->on, agac2->isim, agac2->vize, agac2->final);
    agaclariBirlestir(agac1, agac2->left);
    agaclariBirlestir(agac1, agac2->right);
}

int main() {
	
    node* cift = NULL;
    node* tek = NULL;
	
    FILE* dosya = fopen("ogrenci.txt", "r");
    if (dosya == NULL) {
        printf("Dosya açılamadı.\n");
        return 0;
    }
	
    int on, vize, final;
    char isim[20];
    
	while (fscanf(dosya, "%d %s %d %d", &on, isim, &vize, &final) != EOF) {
        if (on % 2 == 0) {
            cift = yerlestir(cift, on, isim, vize, final);
        } else if (on % 2 == 1) {
            tek = yerlestir(tek, on, isim, vize, final);
        }
    }
    fclose(dosya);
	
	
    printf("cift numarali ogrenciler: (Buyukten kucuge)\n\n");
    BKListele(cift);
    printf("\ncift numarali ogrenciler: (Kucukten buyuge)\n\n");
    KBListele(cift);
    printf("\nTek numarali ogrenciler: (Buyukten kucuge)\n\n");
    BKListele(tek);
    printf("\nTek numarali ogrenciler: (Kucukten buyuge)\n\n");
    KBListele(tek);
	
	
	int num, key = 0;
	printf("\n\n\n\n\nOgrenci numarasi giriniz: ");
	scanf("%d", &num);
	
	if(num % 2 == 0) guncelle(cift, num, &key);
	if(num % 2 == 1) guncelle(tek, num, &key);
	
	if(key == 0) printf("\nBu ogrenci yoktur.\n");
	else{
		printf("\n\n\ncift numarali ogrenciler: (Kucukten buyuge)\n");
    	KBListele(cift);
    	printf("\nTek numarali ogrenciler: (Kucukten buyuge)\n");
    	KBListele(tek);
	}
	
	agaclariBirlestir(cift, tek);
	
	printf("\n\n\n\n\nBirlesik agac (Kucukten buyuge):\n");
    KBListele(cift);
    return 0;
}








//key = 1
//if key == 1 -> ogrenci ismi iste
//
