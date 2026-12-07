#include <stdio.h>
#include <stdlib.h>

char isim[20][20];
int intisim[20][20];
int buyuk[20][20], kucuk[20][20];
int bvize[20], bfinal[20];
int kvize[20], kfinal[20];
float bgo[20], kgo[20];

int GenelOrtBul(int on[], float go[], int vize[], int final[], int uzunluk){
	
	for(int i = 0; i < uzunluk; i++){
		go[i] = (((float)vize[i] * 2) / 5) + (((float)final[i] * 3) / 5);
	}
	
	for(int i = 0; i < uzunluk; i++){
		printf ("%d\t%s\t%d\t%d\t", on[i], isim[i], vize[i], final[i]);
		printf ("genel ortalama = %.2f  \n", go[i]);
	}
	
	float sonuc;
	
	for(int i = 0; i < uzunluk; i++){
		sonuc += go[i];
	}
	
	sonuc /= 10;
	printf ("\nGenel ort. ort = %.2f", sonuc);
	return sonuc;
}

void SiraliDosyayaYaz(float go[], int vize[], int final[], int on[], int uzunluk){
	
	FILE *dosya = fopen("SiralanmisDosya.txt", "w");
	
	int gecici = 0;
	char geciciisim[uzunluk][20];

	for(int i = 0; i < uzunluk; i++){
		for (int j = 0; j < uzunluk; j++){
			if(go[i] < go[j]){
				
				gecici = on[i];
				on[i] = on[j];
				on[j] = gecici;
				
				for(int k = 0; k < 20; k++){
					geciciisim[i][k] = isim[i][k];
					isim[i][k] = isim[j][k];
					isim[j][k] = geciciisim[i][k];
				}
				
				gecici = vize[i];
				vize[i] = vize[j];
				vize[j] = gecici;
				
				gecici = final[i];
				final[i] = final[j];
				final[j] = gecici;
				
				gecici = go[i];
				go[i] = go[j];
				go[j] = gecici;			
			}
		}
	}
	for(int i = 0; i < uzunluk; i++){
		printf ("%d\t%s\t%d\t%d\t%.2f\n", on[i], isim[i],vize[i], final[i], go[i]);
		fprintf (dosya, "%d\t%s\t%d\t%d\t%.2f\n", on[i], isim[i],vize[i], final[i], go[i]);
	}
}

void CIC (int uzunluk){  //char int cevirme
	for(int i = 0; i < uzunluk; i++){
		for(int j = 0; j < uzunluk; j++){
			if(isim[i][j] == 0) break;
			intisim[i][j] = isim[i][j];
		}
	}
}


void IsmeGoreSiraliOlarakDosyalariOlustur (int uzunluk, int on[], float go[], int vize[], int final[], int genelOrt){
	
	FILE *dosya = fopen ("SiralanmisDosya.txt","r");
		
	int geciciisim[uzunluk][20];
	int gecici;
	int a = 0, b = 0, c = 0;
	
	while (! feof (dosya)){
		fscanf(dosya, "%d", &on[c]);
		fscanf(dosya, "%s", &isim[c]);
		fscanf(dosya, "%d", &vize[c]);
		fscanf(dosya, "%d", &final[c]);
		fscanf(dosya, "%d", &go[c]);
		c++;
	}
	c = 0;
	for(int k = 0; k < uzunluk; k++){
		
		if(go[k] > genelOrt) {
			for(int j = 0; j < 20; j++){
				buyuk[a][j] = intisim[k][j];
				bvize[a] = vize[k];
				bfinal[a] = final[k];
				bgo[a] = go[k];
			}
			a++;
		}
		
		else if(go[k] < genelOrt){
			for(int j = 0; j < 20; j++){
				kucuk[b][j] = isim[k][j];
				kvize[b] = vize[k];
				kfinal[b] = final[k];
				kgo[b] = go[k];
			}
			b++;
		}
	}
	
	//fcanf ile al

	//bu dongu genel ortalamadan buyuk olan kisileri alfabetik siraya gore degil tam tersine diziyor 
	for(int i = 0; i < uzunluk	; i++){
		for(int j = i + 1; j < uzunluk; j++){
			
			if(intisim[i][c] == buyuk[j][c]){
				c++;
				j--;
			}
			 
			else if(intisim[i][c] < buyuk[j][c]){		
				for(int k = 0; k < 20; k++){
					geciciisim[i][k] = buyuk[i][k];
					buyuk[i][k] = buyuk[j][k];
					buyuk[j][k] = geciciisim[i][k];
				}
				
				gecici = bvize[i];
				bvize[i] = bvize[j];
				bvize[j] = gecici;
				
				gecici = bfinal[i];
				bfinal[i] = bfinal[j];
				bfinal[j] = gecici;
				
				gecici = bgo[i];
				bgo[i] = bgo[j];
				bgo[j] = gecici;			
				
				c = 0;
			}
		}
	}
	c = 0;
	//bu dongu genel ortalamadan kucuk olan kisileri alfabetik siraya gore degil tam tersine diziyor 
	for(int i = 0; i < uzunluk; i++){
		for(int j = i + 1; j < uzunluk; j++){
			
			if(kucuk[i][c] == kucuk[j][c]){
				c++;
				j--;
			}
			else if(kucuk[i][c] < kucuk[j][c]){
				
				for(int k = 0; k < 20; k++){
					geciciisim[i][k] = kucuk[i][k];
					kucuk[i][k] = kucuk[j][k];
					kucuk[j][k] = geciciisim[i][k];
				}
				
				gecici = kvize[i];
				kvize[i] = kvize[j];
				kvize[j] = gecici;
				
				gecici = kfinal[i];
				kfinal[i] = kfinal[j];
				kfinal[j] = gecici;
				
				gecici = kgo[i];
				kgo[i] = kgo[j];
				kgo[j] = gecici;
				
				c = 0;			
			}		
			//fatma olmadi bi turlu
		}
	}
	fclose(dosya);
	
	dosya = fopen ("yuksek.txt","w");
	for(int i = a - 1; i >= 0; i--){
		
		for(int j = 0; j < 10; j++){
			printf("%c", buyuk[i][j]);
			fprintf(dosya, "%c", buyuk[i][j]);
		}
		printf ("\t%d\t%d\t%.2f\n", bvize[i], bfinal[i], bgo[i]);
		fprintf (dosya, "\t%d\t%d\t%.2f\n", bvize[i], bfinal[i], bgo[i]);
	}
	fclose(dosya);
	
	printf("\n\n");
	
	dosya = fopen ("dusuk.txt","w");
	for(int i = b - 1; i >= 0; i--){
		for(int j = 0; j < 10; j++){
			printf("%c", kucuk[i][j]);
			fprintf(dosya, "%c", kucuk[i][j]);
		}
		printf ("\t%d\t%d\t%.2f\n", kvize[i], kfinal[i], kgo[i]);
		fprintf (dosya, "\t%d\t%d\t%.2f\n", kvize[i], kfinal[i], kgo[i]);
	}
	fclose(dosya);
}

int main () {
	
	FILE *dosya = fopen("Ogrenci.txt","r");
	//if(dosya == NULL) printf ("Dosya bulunamadi.");
	
	int on[10], vize[10], final[10], i = 0;
	float go[10];
	
	while (! feof (dosya)){
		fscanf(dosya, "%d", &on[i]);
		fscanf(dosya, "%s", &isim[i]);
		fscanf(dosya, "%d", &vize[i]);
		fscanf(dosya, "%d", &final[i]);
		i++;
	}
	
	int uzunluk = i; //kisi sayisi
	int genelOrt = GenelOrtBul(on, go, vize, final, uzunluk);
	
	printf("\n\n");

	SiraliDosyayaYaz(go, vize, final, on, uzunluk);

	printf("\n");

	CIC(uzunluk);

	printf("\n");

	IsmeGoreSiraliOlarakDosyalariOlustur(uzunluk, on, go, vize, final, genelOrt);
	
	fclose(dosya);
	return 0;
}
