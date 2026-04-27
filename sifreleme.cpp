#include <iostream>
#include <string>
#include <cstdlib> // rand() ve srand() için
#include <ctime>   // time() için

using namespace std;

// Sadece struct kullanýyoruz - Sýnýf (class) yok
struct KriptoHucre {
    string koordinat;
    char harf; // Karmaþýklýðý önlemek için Ýngilizce karakter tabanlý
};

// Senin kaðýdýndaki mantýktan derlenmiþ örnek matris (Sözlük)
// Ýstediðin gibi geniþletip deðiþtirebilirsin
KriptoHucre sozluk[] = {
    {"A1", 'A'}, {"B1", 'B'}, {"B2", 'P'}, {"C1", 'C'}, {"C2", 'I'},
    {"D1", 'D'}, {"D2", 'K'}, {"D3", 'S'}, {"E1", 'E'}, {"E2", 'L'}, {"E3", 'T'},
    {"F1", 'F'}, {"F2", 'M'}, {"F3", 'U'}, {"G1", 'G'}, {"G2", 'N'}, {"G3", 'V'},
    {"H1", 'H'}, {"H2", 'O'}, {"H3", 'Y'}, {"11", 'R'}, {"12", 'Z'}
};

// Sözlükteki toplam eleman sayýsýný hesaplatýyoruz
int sozlukBoyutu = sizeof(sozluk) / sizeof(sozluk[0]);

// Belirlenen uzunlukta rastgele GERÇEK þifreyi üreten fonksiyon
string rastgeleSifreUret(int uzunluk) {
    string uretilenSifre = "";
    for (int i = 0; i < uzunluk; i++) {
        // Sözlük boyutuna göre rastgele bir indeks seç
        int rastgeleIndex = rand() % sozlukBoyutu;
        uretilenSifre += sozluk[rastgeleIndex].harf;
    }
    return uretilenSifre;
}

// Gerçek þifreyi senin matrisine göre þifreleyen (Encrypt) fonksiyon
string sifrele(string hamMetin) {
    string sifreliMetin = "";

    // Kelimenin her bir harfi için dön
    for (int i = 0; i < hamMetin.length(); i++) {
        // Harfi sözlükte ara
        for (int j = 0; j < sozlukBoyutu; j++) {
            if (hamMetin[i] == sozluk[j].harf) {
                sifreliMetin += sozluk[j].koordinat;
                break; // Eþleþme bulununca aramayý kes
            }
        }
    }
    return sifreliMetin;
}

int main() {
    // Rastgelelik için sistem saatini tohum (seed) olarak veriyoruz
    srand(time(0));

    int uzunluk;
    cout << "Kac karakterli rastgele bir sifre uretilsin? (En az 8): ";
    cin >> uzunluk;

    if (uzunluk < 8) {
        cout << "Guvenlik geregi uzunluk otomatik olarak 8'e ayarlandi." << endl;
        uzunluk = 8;
    }

    // 1. Aþama: Rastgele ham þifreyi üret
    string gercekSifre = rastgeleSifreUret(uzunluk);

    // 2. Aþama: Ham þifreyi kriptolojik matrise göre dönüþtür
    string kriptoluSifre = sifrele(gercekSifre);

    // Çýktýlar
    cout << "------------------------------------------------" << endl;
    cout << "Uretilen Ham Sifre   : " << gercekSifre << endl;
    cout << "Kriptolanmis Koordinat: " << kriptoluSifre << endl;
    cout << "------------------------------------------------" << endl;

    return 0;
}