#include <stdio.h>
#include <string.h>

// 3 STRUCT
struct Toko {
    char nama[30];
    char alamat[50];
};

struct Menu {
    char nama[30]; // 10. STRING
    int harga;
};

struct Keranjang {
    char nama[30];
    int qty;
    int harga_satuan;
    int subtotal;
};

// ==========================================
// FUNGSI DI LUAR MAIN
// ==========================================

// Fungsi 1: Mengatur info toko (Pointer)
void setToko(struct Toko *t) {
    strcpy(t->nama, "TEN COFFE & KITCHEN");
    strcpy(t->alamat, "Jl. Contoh No. 123, Kotamu");
}

// Fungsi 2: Menampilkan menu (Basic I/O & Loops)
void tampilkanMenu(struct Menu daftar[], int jml) {
    printf("\n=== DAFTAR MENU TEN COFFE ===\n");
    for (int i = 0; i < jml; i++) {
        // 3. Operator & Expression
        printf("%d. %s - Rp %d\n", i + 1, daftar[i].nama, daftar[i].harga);
    }
}

// Fungsi 3: Menghitung total harga (Rekursif)
int hitungRekursif(int harga[], int n) {
    if (n <= 0) return 0; // Base case (kondisi berhenti)
    return harga[n - 1] + hitungRekursif(harga, n - 1); // 3. Operator
}

// Fungsi 4: Menghitung pajak (Pointer & Decision)
void tambahPajak(int *total) {
    // 4. Decision (If-Else) & 3. Operator (Penambahan Pajak 10%)
    int pajak = *total * 0.10;
    *total += pajak;
}

// Fungsi 5: Menambahkan item ke keranjang (Otomatis gabung jika menu sama)
void tambahPesanan(struct Keranjang cart[], int *jmlCart, struct Menu daftar[], int idx, int qty) {
    int sudahAda = -1;

    for (int i = 0; i < *jmlCart; i++) {
        if (strcmp(cart[i].nama, daftar[idx].nama) == 0) {
            sudahAda = i;
            break;
        }
    }

    if (sudahAda != -1) { //jika menunya sudah pernah dipilih sebelumnya, dibagian ini tinggal menambah jumlah yang baru ke yang lama
        cart[sudahAda].qty += qty; //menghitung ulang subtotalnya dengan jumlah yg baru dikali harga satuan yang ada di keranjang
        cart[sudahAda].subtotal = cart[sudahAda].qty * cart[sudahAda].harga_satuan;
    } else { //kalau menunya belum ada di keranjang, kita memasukkan data baru ke slot array cart berikutnya
        strcpy(cart[*jmlCart].nama, daftar[idx].nama); //
        cart[*jmlCart].qty = qty; //memasukkan jumlaah porsi yang dibesar
        cart[*jmlCart].harga_satuan = daftar[idx].harga; //mengambil harga asli didaftar menu
        cart[*jmlCart].subtotal = daftar[idx].harga * qty; //hitung subtotal dengan harga dikali jumlah pesanan
        (*jmlCart)++; //menambah jumlah menu yang berbeda dikeranjang
    }
}

//untuk menampilkan struk belanjaan yang lengkap di layar 
void tampilkanStruk(struct Toko t, char namaPembeli[], int noMeja, struct Keranjang cart[], int jmlItem, int totalAwal, int pajak, int totalAkhir) {
    printf("\n==================================\n");
    printf("         %s      \n", t.nama); //menampilkan nama toko
    printf("==================================\n"); //menampilkan alamat toko
    printf(" %s\n", t.alamat); //menampilkan alamat toko
    printf("----------------------------------\n");
    printf(" Nama Pembeli : %s\n", namaPembeli); //menampilkan nama pembeli 
    printf(" No. Meja     : %d\n", noMeja); //menampilkan nomor meja pembeli
    printf(" Pembayaran   : QRIS\n"); //
    printf("----------------------------------\n");

    //looping buat menyetak semua item yang dibeli oleh pembeli satu per satu dari keranjang
    for(int i = 0; i < jmlItem; i++) {
        printf(" %s\n", cart[i].nama);
        printf(" %dx   @%d          Rp %d\n", cart[i].qty, cart[i].harga_satuan, cart[i].subtotal);
    }

    //bagian ini menampilkan rincian akhir seperti subtotal, pajak dan total bayar
    printf("----------------------------------\n");
    printf(" Subtotal               Rp %-6d\n", totalAwal);
    printf(" Pajak (10%)            Rp %-6d\n", pajak);
    printf("----------------------------------\n");
    printf(" TOTAL BAYAR            Rp %-6d\n", totalAkhir);
    printf("==================================\n");
    printf("      Terima Kasih & Selamat      \n");
    printf("           Menikmati!             \n");
    printf("==================================\n");
}

// ==========================================
// FUNGSI UTAMA (MAIN)
// ==========================================
int main() {
    struct Toko myStore;
    setToko(&myStore); //unutuk memanggil fungsi supaya ngeset data nama dan alamat toko pakai pointer

    //variabel untuk menyimpan data pembeli
    char nama_pembeli[30]; 
    int no_meja;

    struct Menu daftar[6] = { //array of struct untuk menampung daftar menu makanan dan minuman beserta harganya
        {"Bakso", 20000},
        {"Ayam Rica", 25000},
        {"Pempek", 15000},
        {"Kebab", 25000},
        {"Mineral Water", 5000},
        {"Sanger", 15000}
    };

    struct Keranjang cart[10];
    int jmlCart = 0; //tanda bahwa di keranjang dimulai dari 0 item

    int pilihan, qty;
    int *ptr_pilihan = &pilihan; //ponter yang menunjuk ke alamat memori variabel pilihan
    char lanjut = 'y'; //variabel untuk mengontrol perulangan nambah menu, jika pengguna mengetik y maka otomatis akan lanjut

    // untuk mwnginpur data pembeli
    printf("=== SELAMAT DATANG DI TEN COFFE ===\n"); //nampilin teks di layar
    printf("Masukkan Nama Pembeli : ");
    scanf(" %[^\n]s", nama_pembeli); // buat nerima input dan pakai %[^\n]s biar bisa baca string yang ada spasi (string cuma bisa baca sampai newline
    printf("Masukkan Nomor Meja   : ");
    scanf("%d", &no_meja); //nerima input dan di simpan di alamat variabel no_meja

    tampilkanMenu(daftar, 6); //manggil fungsi buat nampilin daftar 6 menu

    while (lanjut == 'y' || lanjut == 'Y') { //operator assignment, selama input yang dikasih y/Y pembeli bisa nambah pesanan
        printf("\nPilih nomor menu (1-6): "); 
        scanf("%d", &ptr_pilihan); // dia bakal baca pilihan no menu dan simpannya di alamat memori

        if (*ptr_pilihan >= 1 && *ptr_pilihan <= 6) {//keputusan, ini opertor assignment and, kedua kondisi harus true. Nanti di cek, apa inputan yang diberikan sesuai syarat
            int idx = *ptr_pilihan - 1; //nanti input bakal disimpan lewat alamat memori, dan dikurang 1 karena array dimulai dari 0, nilai bakal disimpan ke variabel idx
            printf("Masukkan jumlah porsi/gelas: ");
            scanf("%d", &qty); //input yang diberikan bakal disimpan ke alamat qty

            if (qty > 0) { //decisions
                tambahPesanan(cart, &jmlCart, daftar, idx, qty); //pemanggilan fungsi
                printf("-> Berhasil ditambahkan ke keranjang!\n"); 
            } else { //kalo ga milih bakal keluar output dibawah
                printf("-> Jumlah pesanan minimal 1!\n");
            }
        } else { //ini juga sama, kalo ga memenuhi syarat pertama bakal print ini kalo input angka <=0 atau >6
            printf("-> Pilihan menu tidak valid!\n");
        }
        
        while (1) { //ini kondisi perulangan dimana isinya true, ketika user ketik huruf selain y, Y, n, atau N program bakal ngulang sampai dia input huruf yang benar
            printf("Mau tambah menu lain? (y/n): ");
            scanf(" %c", &lanjut); //input bakal disimpan di alamat variabel lanjut, pakai %c karena y/n itu 1 charachter
            
            if (lanjut == 'y' || lanjut == 'Y' || lanjut == 'n' || lanjut == 'N') { // decisions
                break; // Kalo seandainya memenuhi persyaratan, dia bakal keluar dari loop
            } else {
                printf("-> Input tidak valid! Harap masukkan huruf 'y' atau 'n'.\n"); // kalo ga memenuhi, ini output yang ditampilkan
            }
        }
    }

    // Jika keranjang ada isinya, hitung dan cetak struk
    if (jmlCart > 0) { //decisions
        int hargaList[10]; //variabel array buat nampung 10 karakter
        for(int i = 0; i < jmlCart; i++) { //perulangan, tiap i < jmlCart ; i++
            hargaList[i] = cart[i].subtotal; //nilai subtotal harga dari tiap produk yang ada di cart bakal dipindahin ke hargaList
        }

        int total_awal = hitungRekursif(hargaList, jmlCart); // kita manggil fungsi rekursif dengan argumenn hargaList dan jmlCart terus hasilnya bakal disimpan ke total_awal
        
        int total_akhir = total_awal; //nilai dari total_awal bakal di simpan ke kanan, yaitu variabel total_akhir
        tambahPajak(&total_akhir); /* manggil fungsi buat hitung pajak 10%, kita pakai pointer biar nanti hasil akhirnya itu berubah juga diluar fungsi.
                                    Karena fungsi itu langsung datang ke alamat memorinya*/
        
        int pajak = total_akhir - total_awal; //exprssion, nilai dari pengurangan total_akhir - total_awal bakal disimpan ke variabel pajak

        // Panggil fungsi cetak struk
        tampilkanStruk(myStore, nama_pembeli, no_meja, cart, jmlCart, total_awal, pajak, total_akhir); //ini kita panggil fungsi lagi dengan 8 argumen
    } else {
        printf("\nBelum ada pesanan yang dibuat.\n"); //output yang bakal ditampilin ke layar
    }

    return 0;
}
