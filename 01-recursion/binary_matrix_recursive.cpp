#include <stdio.h>
#include <stdlib.h>
#include <time.h>


//indexler 0dan basliyor.9


int mat[100][100];
int ebi1, ebi2, ebi3, ebj1, ebj2, ebj3;

void MatrisUret(int N, int i, int j){	
	if (i > N) return;
	
	for (j = 0; j < N; j++){
		mat[i][j] = rand() % 2;
		if ((j >= 2) && (mat[i][j] == mat[i][j - 1]) && (mat[i][j] == mat[i][j - 2])){		
			if(mat[i][j] == 1) mat[i][j] = 0;
			else if(mat[i][j] == 0) mat[i][j] = 1;		
		}
	}
	return MatrisUret(N, i + 1, j);
}


int YAB(int N, int i, int j, int sayac, int a){
	if(j >= N) return a; 
	//printf ("\nJ = %d", j);
	
	for(i = 0; i < N - 1; i++){
		if(mat[i][j] == 1 && mat[i + 1][j] == 0){
			sayac++;
			if(sayac > a) {
				a = sayac;
				ebi1 = i + 2;
				ebj1 = j;
			}
			//printf ("\nsayac = %d  i = %d, j = %d", sayac, i, j);
			i++;
		}
		else{
			sayac = 0;
		}
	}
	YAB(N, i, j + 1, 0, a);
}

int SSB(int N, int i, int j, int sayac, int a){
	if(i >= N) return a; 
	//printf ("\ni = %d", i);
	
	for(j = 0; j < N - 1; j++){	
		if(mat[i][j] == 1 && mat[i][j + 1] == 0){
			sayac++;
			if(sayac > a) {
				a = sayac;
				ebi2 = i;
				ebj2 = j + 2;
			}
			//printf ("\nsayac = %d  i = %d, j = %d", sayac, i, j);
			j++;
		}
		else{
			sayac = 0;
		}
	}
	SSB(N, i + 1, j, 0, a);
}

int CB(int N, int i, int j, int sayac, int a){
	if(i >= N) return a;
	if(mat[i][j] == 1 && mat[i + 1][j + 1] == 0){
		sayac++;
		if(sayac > a) {
			a = sayac;
			ebi3 = i;
			ebj3 = j;
		}
		//printf ("\nsayac = %d  i = %d, j = %d", sayac, i, j);
		i++;
		j++;
	}
	
	CB(N, i + 1, j + 1, 0, a);
}



int main () {
	
	srand(time(NULL));
	int N, i = 0, j = 0;
	int sayac = 0, a = 0; //a = en buyuk sayac
	printf ("N giriniz");
	scanf ("%d", &N);
	
	MatrisUret(N, i, j);
	
	printf ("\nMatris:\n");
	for (j = 0; j < N; j++){
		for (int k = 0; k < N; k++){
			printf ("%d  ", mat[j][k]);
		}
		printf ("\n");
	}
	
	
	int a1 = YAB(N, 0, 0, sayac, a); //yukardan asagi bulma
	int a2 = SSB(N, 0, 0, sayac, a); //soldan saga bulma
	printf ("\n");
	int a3 = CB(N, 0, 0, sayac, a); //capraz bulma
	
	//printf ("\na1 = %d   a2 = %d   a3 = %d", a1, a2, a3);
	//printf ("\ni1 = %d   i2 = %d   i3 = %d", ebi1, ebi2, ebi3);
	//printf ("\nj1 = %d   j2 = %d   j3 = %d", ebj1, ebj2, ebj3);
	
	int basladigiyer1, basladigiyer2, basladigiyer3;

	if(a1 > a2 && a1 > a3){ //yukaridan asagi buyuk
		//iki katini i den cikar
		basladigiyer1 = ebi1 - (2 * a1);
		printf ("\nEn uzun 10larin oldugu yer yukaridan asagi %d kadar ve basladigi yer i = %d, j = %d\n", a1, basladigiyer1, ebj1);
	}
	else if(a2 > a1 && a2 > a3){ //soldan saga buyuk
		//iki katini jden cikar
		basladigiyer2 = ebj2 - (2 * a2);
		printf ("\nEn uzun 10larin oldugu yer soldan saga %d kadar ve basladigi yer i = %d, j = %d\n", a2, ebi2, basladigiyer2);
	}
	else if(a3 > a1 && a3 > a2){ //capraz buyuk
		printf ("\nEn uzun 10larin oldugu yer capraz %d kadar ve basladigi yer i = %d, j = %d\n", a3, ebi3, ebj3);
	}else{
		printf ("\nEsit uzunlukta\n");
	}



	return 0;
}
