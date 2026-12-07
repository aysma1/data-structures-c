#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// Düğüm yapısı
typedef struct Node {
    int hedef;
    int agirlik;
    struct Node* sonraki;
} Node;

// Graf yapısı
typedef struct Graf {
    int boyut;
    Node** komsulukListesi;
} Graf;

// Graf oluşturma fonksiyonu
Graf* grafOlustur(int boyut) {
    Graf* graf = (Graf*)malloc(sizeof(Graf));
    graf->boyut = boyut;
    graf->komsulukListesi = (Node**)malloc(boyut * sizeof(Node*));

    for (int i = 0; i < boyut; i++) {
        graf->komsulukListesi[i] = NULL;
    }

    return graf;
}

// Kenar ekleme fonksiyonu
void kenarEkle(Graf* graf, int kaynak, int hedef, int agirlik) {
    // Kaynak -> Hedef kenarı eklenir
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->hedef = hedef;
    newNode->agirlik = agirlik;
    newNode->sonraki = graf->komsulukListesi[kaynak];
    graf->komsulukListesi[kaynak] = newNode;

    // Hedef -> Kaynak eklenmesi (graf yönsüzse, bu satır aktifleştirilebilir)
    // Node* reverseNode = (Node*)malloc(sizeof(Node));
    // reverseNode->hedef = kaynak;
    // reverseNode->agirlik = agirlik;
    // reverseNode->sonraki = graf->komsulukListesi[hedef];
    // graf->komsulukListesi[hedef] = reverseNode;
}

// Bellek temizleme fonksiyonu
void grafiTemizle(Graf* graf) {
    for (int i = 0; i < graf->boyut; i++) {
        Node* komsu = graf->komsulukListesi[i];
        while (komsu != NULL) {
            Node* temp = komsu;
            komsu = komsu->sonraki;
            free(temp);
        }
    }
    free(graf->komsulukListesi);
    free(graf);
}

// Dijkstra algoritması
int dijkstra(Graf* graf, int baslangic) {
    int n = graf->boyut;
    int* mesafeler = (int*)malloc(n * sizeof(int)); // Düğümlere olan mesafeler
    int* ziyaretEdilen = (int*)malloc(n * sizeof(int)); // Ziyaret edilen düğümler

    // Başlangıçta tüm düğümler için mesafeyi çok büyük (INT_MAX) olarak ayarlıyoruz
    for (int i = 0; i < n; i++) {
        mesafeler[i] = INT_MAX;
        ziyaretEdilen[i] = 0; // Hiçbir düğüm ziyaret edilmedi
    }

    mesafeler[baslangic] = 0; // Başlangıç düğümüne olan mesafe sıfırdır

    for (int i = 0; i < n; i++) {
        // Ziyaret edilmemiş ve en kısa mesafeye sahip düğümü bul
        int minMesafe = INT_MAX;
        int u = -1;
        for (int j = 0; j < n; j++) {
            if (!ziyaretEdilen[j] && mesafeler[j] < minMesafe) {
                minMesafe = mesafeler[j];
                u = j;
            }
        }

        if (u == -1) {
            break; // Eğer ziyaret edilmemiş düğüm kalmadıysa dur
        }

        ziyaretEdilen[u] = 1; // Bu düğümü ziyaret ettik

        // Komşu düğümlere mesafeleri güncelle
        Node* komsu = graf->komsulukListesi[u];
        while (komsu) {
            int v = komsu->hedef;
            int agirlik = komsu->agirlik;
            if (mesafeler[u] != INT_MAX && mesafeler[v] > mesafeler[u] + agirlik) {
                mesafeler[v] = mesafeler[u] + agirlik;
            }
            komsu = komsu->sonraki;
        }
    }

    // En uzun süreyi hesapla (eğer herhangi bir düğüm ulaşılabilir değilse -1 döndür)
    int maxMesafe = 0;
    for (int i = 0; i < n; i++) {
        if (mesafeler[i] == INT_MAX) {
            free(mesafeler);
            free(ziyaretEdilen);
            return -1; // Eğer ulaşılmayan bir düğüm varsa, -1 döndür
        }
        if (mesafeler[i] > maxMesafe) {
            maxMesafe = mesafeler[i];
        }
    }

    free(mesafeler);
    free(ziyaretEdilen);

    return maxMesafe; // Tüm düğümlere sinyalin ulaşması için geçen en uzun süre
}

int main() {
    int n = 6; // Düğüm sayısı
    int k = 0; // Başlangıç düğümü (0 numaralı düğüm)

    // Grafı oluşturuyoruz
    Graf* graf = grafOlustur(n);

    // Kenarları ekliyoruz (kaynak, hedef, mesafe)
    kenarEkle(graf, 0, 1, 2);  // 1 -> 2
    kenarEkle(graf, 0, 2, 3);  // 1 -> 3
    kenarEkle(graf, 1, 2, 1);  // 2 -> 3
    kenarEkle(graf, 1, 3, 4);  // 2 -> 4
    kenarEkle(graf, 2, 4, 5);  // 3 -> 5
    kenarEkle(graf, 2, 5, 8);  // 3 -> 6
    kenarEkle(graf, 3, 5, 6);  // 4 -> 6
    kenarEkle(graf, 4, 5, 2);  // 5 -> 6
	
    // Dijkstra algoritmasını çağırıyoruz ve sonucu yazdırıyoruz
    int sonuc = dijkstra(graf, k);
    printf("Tüm düğümlerin sinyali alması için gereken en uzun süre: %d\n", sonuc);

    // Bellek temizleme
    grafiTemizle(graf);

    return 0;
}

