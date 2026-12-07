#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int sayim[100];  //normal sayi
int ismim[100];  //normal isim
int bsayim[100];  //binary sayi
int bismim[100];  //binary isim
int dsayim[100];  //duzeltilmis sayi
int dismim[100];  //duzeltilmis isim
int binary = 1;



void SBC(int suzunluk) {
    for (int i = 0; i < suzunluk; i++) {
		int temp = sayim[i];
        int yeni = 0;
        int binary = 1;
        
        while (temp > 0) {
            yeni += (temp % 2) * binary;
            temp /= 2;
            binary *= 10;
        }
        bsayim[i] = yeni;
	}
        
    printf ("\nSayilarin binary = ");
    for(int i = 0; i < suzunluk; i++){
    	printf ("%d ", bsayim[i]);
	}
 }//bsayimda binaryleri var.


void HBC(int i, int kuzunluk){
	int temp = ismim[i];
	if(i > kuzunluk - 1) return;
	int yeni = 0;
	while(temp > 0){
		yeni += (temp % 2) * binary;
		temp /= 2;
		binary *= 10;
	}
	bismim[i] = yeni;
	bismim[i] += 100000000;
	binary = 1;
	printf("%d ", bismim[i]);
	return HBC(i + 1, kuzunluk); 
} //bismimde binaryleri var.




void EK(long long int dizi[],int i, int j, int sayac, int kuzunluk2){   //encode karakterler islemi
	
	if(j == kuzunluk2) return;

	dizi[j] = dizi[j] | 1;
	dizi[j] = dizi[j] << 8;
	dizi[j] = dizi[j] | ismim[i];
	printf (" %lld ", dizi[j]);

	
	sayac++;
	i++;
	if(sayac % 3 == 0) {
		printf ("\n");
		return EK(dizi, i, j + 1, sayac, kuzunluk2);
	}
	else return EK(dizi, i, j, sayac, kuzunluk2);
}


void ES(long long int dizi[],int i, int j, int sayac){   //encode sayi islemi
	if(i < 0) return;	
	dizi[j] += bsayim[i];
	printf ("%lld ", dizi[j]);
	dizi[j] = dizi[j] << 4;
	sayac++;
	i--;
	if(sayac % 6 == 0) {
		printf ("\n");
		return ES(dizi, i, j + 1, sayac);
	}
	else return ES(dizi, i, j, sayac);
}


void DK(long long int dizi[], int k, int l, int kuzunluk) {
	
	if(k == kuzunluk) return;
	//diziyi yada ile cevir
	//8 kaydir 1 kaydir.
	dismim[k] = dizi[l] & 11111111;
	dizi[l] = dizi[l] >> 8;
	printf ("%d ", dismim[k]);
	k++;
	
	if(k == 3){
		dizi[l] = dizi[l] >> 1;
		l++;
	}
	 
	return DK(dizi, k, l, kuzunluk);	
}

void DS(long long int dizi[], int k, int l, int suzunluk) {
	
	if(k == suzunluk) return;
	//diziyi yada ile cevir
	//8 kaydir 1 kaydir.
	dsayim[k] = dizi[l] & 1111;
	dizi[l] = dizi[l] >> 4;
	printf ("%d ", dsayim[k]);
	k++;
	
	if(k == 3){
		dizi[l] = dizi[l] >> 1;
		l++;
	}
	
	return DK(dizi, k, l, suzunluk);	
}

int main(){
	
	int i = 0, j = 0;
	int sayac = 0;
	int sayi = 231229046;
	char isim[] = "ayse acar";
	int temp = sayi;
	
	//sayimizi diziye aktardik
	while (temp > 0){
		sayim[sayac] = temp % 10;
		temp /= 10;
		sayac++;
	}
	
	int kuzunluk = sizeof(isim) / sizeof(char) - 1;
	int suzunluk = sayac;
	printf ("Karakterlerin uzunluk = %d, sayilarin uzunluk = %d", kuzunluk, suzunluk);
	
	printf ("\nSayimiz = ");
	
	for (int i = sayac - 1; i > -1; i--){
		printf ("%d", sayim[i]);
	}
	
	printf ("\nIsmimiz = ");
	printf ("%s", isim);
	printf ("\nASCII ismimiz = ");
	
	//ismimizi int diziye aktardik
	for(int i = 0; i < kuzunluk; i++){
		ismim[i] = isim[i];
		printf ("%d ", ismim[i]);
	}
	
	//uzunluklari bolup 1 ekleme
	int kuzunluk2 = kuzunluk / 3;
	if(kuzunluk % 3 != 0) kuzunluk2 += 1;
	
	int suzunluk2 = suzunluk / 6;
	if(kuzunluk % 6 != 0) suzunluk2 += 1;
	
	int N = kuzunluk2 + suzunluk2 - 1;
	long long int dizi[N];
	
	
	for(int k = 0; k < N + 1; k++){
		dizi[k] = 0;
	}	
	
	printf ("\n");
	i = 0;
	SBC(suzunluk);          //sayilari binary cevirme
	printf ("\nHarflerin binary = ");
	HBC(i, kuzunluk);          //harfleri binary cevirme
	
	i = 0;
	printf ("\n\nEncode harf hali\n");
	EK(dizi, i, 0, 0, kuzunluk2); //encode karakter
	
	j = kuzunluk2;
	i = suzunluk - 1;
	printf ("\nEncode sayi hali\n");
	ES(dizi, i, j, 0); //encode sayi
	
	for(int k = 0; k < 100; k++){
		dismim[k] = 0;
		dsayim[k] = 0;
	}
	
	
	printf ("\n\nDecode harf hali\n");
	DK(dizi, 0, 0, kuzunluk); //decode karakter
	
	printf ("\n\nDecode sayi hali\n");
	DS(dizi, 0, 0, suzunluk); //decode sayi
	
	
	
	//BUNDAN SONRA BINARY ALIRSAK SAYIYA CEVIRICEZ
	//SAYI ALAMIYTORUM	return 0;
}
