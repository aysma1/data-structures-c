#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
	int deger;
	struct Node* sonraki;
}Node;

typedef struct HashNode{
	void* adres;
    struct HashNode* sonraki;
}HashNode;

typedef struct HashTable {
    int boyut;
    HashNode** buckets;
} HashTable;

Node* NodeOlustur(int deger) {
    Node* yeni = (Node*)malloc(sizeof(Node));
    yeni->deger = deger;
    yeni->sonraki = NULL;
    return yeni;
}

HashNode* HashNodeOlustur(void* adres){
	HashNode* yeniHash = (HashNode*) malloc (sizeof(HashNode));
	yeniHash->adres = adres;
	yeniHash->sonraki = NULL;
	return yeniHash;
}

HashTable* HashTableOlustur(int boyut){
	HashTable* yeniTable = (HashTable*) malloc (sizeof(HashTable));
	yeniTable->boyut = boyut;
	yeniTable->buckets = (HashNode**)malloc(boyut * sizeof(HashNode*));
	for(int i = 0;i < boyut; i++){
		yeniTable->buckets[i] = NULL;
	}
	return yeniTable;
}

int hashFonksiyon(void* adres, int boyut){
	return ((unsigned long long) adres) % boyut;
}

void HashTablosunaEkle(HashTable* table, int index, void* adres){
	
	HashNode* yeni = HashNodeOlustur(adres);
	yeni->sonraki = table->buckets[index];
	table->buckets[index] = yeni;
	
}

int HashTablosundaVarMi(Node* iter, int index, HashTable* table){
	
	HashNode* node = table->buckets[index];
	
	while(node){
		if(node->adres == iter) return 1;
		node = node->sonraki;
	}
	
	return 0;
}

int DonguTespitEt(Node* root, HashTable* table) {
	
    Node* iter = root;
    
    while (iter) {
    	int index = hashFonksiyon(iter, table->boyut);
        if (HashTablosundaVarMi(iter, index, table)) {
            return 1;
        }
        HashTablosunaEkle(table, index, iter);
        iter = iter->sonraki;
    }
    return 0;
}

int main(){
	
	Node* root = NodeOlustur(3);
	root->sonraki = NodeOlustur(2);
	root->sonraki->sonraki = NodeOlustur(0);
	root->sonraki->sonraki->sonraki = NodeOlustur(4);
	
	root->sonraki->sonraki->sonraki->sonraki = root->sonraki;  //4. dugumu 2.ye bagliyor.
	
	HashTable* table = HashTableOlustur(10);
	
	if(DonguTespitEt(root, table)) printf("Dongu vardir.");
	else printf("Dongu yoktur.");
	
	
	return 0;
}
