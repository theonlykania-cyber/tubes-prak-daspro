#include <stdio.h>
#include <string.h>

//Struct
struct Toko { 
    char nama[40]; //char array untuk menyimpan nama menu
    char alamat[70];
};
    struct menu{  
        char nama[40]; //char array untuk menyimpan nama menu
        int harga; //int untuk menyimpan harga menu
    };
struct keranjang{
    char nama[40]; //char array untuk menyimpan nama menu
    int qty; //int untuk menyimpan jumlah pesanan
    int harga_satuan; //int untuk menyimpan harga satuan menu
    int subtotal; //int untuk menyimpan subtotal harga menu
};

//Fungsi di luar main

//---Fungsi  1: Mengatur informasi toko menggunakan pointer---//
void setTokoInfo(struct Toko *toko, const char *nama, const char *alamat) {
    strncpy(toko->nama, nama, sizeof(toko->nama) - 1);
    toko->nama[sizeof(toko->nama) - 1] = '\0'; //untuk memastikan string null-terminated

    strncpy(toko->alamat, alamat, sizeof(toko->alamat) - 1);
    toko->alamat[sizeof(toko->alamat) - 1] = '\0';
}

//---Fungsi 2: Menampilkan informasi menu menggunakan Basic I/O dan Loops---//
void displayMenu(struct menu daftar[], int jumlahMenu) {
    printf("\n ===DAFTAR MENU TEN COFFEE===\n");
    for (int i = 0; i < jumlahMenu; i++) {
        //Operator & Expression: Mengakses elemen array menggunakan indeks
        printf("%d. %s - Rp %d\n", i + 1, daftar[i].nama, daftar[i].harga); //Menggunakan operator . untuk mengakses anggota struct
    }
}

//---Fungsi 3: Menghitung Total Harga (Rekursif)---//
int hitungRekursif(int harga[], int qty[], int n)
{
    if (n <= 0) { // Base case: jika tidak ada item, total harga adalah 0
        return 0; // Operator & Expression: Mengembalikan nilai 0 sebagai total harga
    }

    return harga[n - 1] * qty[n - 1] + hitungRekursif(harga, qty, n - 1);
}

//---Fungsi 4: Menghitung Pajak menggunakan Poiner dan Decision---//
void hitungPajak(int totalHarga, float *pajak) {
    if (totalHarga > 0) { // Decision(If-Else): Jika total harga lebih dari 0 maka hitung pajak
        *pajak = totalHarga * 0.1; // Menghitung pajak 10% dari total harga
    } else {
        *pajak = 0; // Jika total harga tidak valid, pajak adalah 0
    }
}

//---Fungsi 5: Menambahkan item ke keranjang dan otomatis gabung kalau menunya sama---//
void tambahPesanan(struct keranjang cart[], int jmlCart, struct menu daftar[], int idx,int qty)
{
    int sudahAda = -1; // Inisialisasi variabel untuk mengecek apakah item sudah ada di keranjang
    
    for (int i = 0; i < jmlCart; i++) {
        if (strcmp(cart[i].nama, daftar[idx].nama) == 0) { // Decision(If-Else): Jika nama menu sama maka gabungkan
            sudahAda = i; // Menyimpan indeks item yang sudah ada di keranjang
            break; // Keluar dari loop karena item sudah ditemukan
        }
    }
}





