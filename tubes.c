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
// 6 FUNGSI DI LUAR MAIN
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

    if (sudahAda != -1) {
        cart[sudahAda].qty += qty;
        cart[sudahAda].subtotal = cart[sudahAda].qty * cart[sudahAda].harga_satuan;
    } else {
        strcpy(cart[*jmlCart].nama, daftar[idx].nama);
        cart[*jmlCart].qty = qty;
        cart[*jmlCart].harga_satuan = daftar[idx].harga;
        cart[*jmlCart].subtotal = daftar[idx].harga * qty;
        (*jmlCart)++;
    }
}

// Fungsi 6: Mencetak struk kasir
void tampilkanStruk(struct Toko t, char namaPembeli[], int noMeja, struct Keranjang cart[], int jmlItem, int totalAwal, int pajak, int totalAkhir) {
    printf("\n==================================\n");
    printf("         %s      \n", t.nama);
    printf("==================================\n");
    printf(" %s\n", t.alamat);
    printf("----------------------------------\n");
    printf(" Nama Pembeli : %s\n", namaPembeli);
    printf(" No. Meja     : %d\n", noMeja);
    printf(" Pembayaran   : QRIS\n");
    printf("----------------------------------\n");
    
    for(int i = 0; i < jmlItem; i++) {
        printf(" %s\n", cart[i].nama);
        printf(" %dx   @%d          Rp %d\n", cart[i].qty, cart[i].harga_satuan, cart[i].subtotal);
    }
    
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
    setToko(&myStore); 

    // 2. Variable & Memory Address untuk Pembeli
    char nama_pembeli[30];
    int no_meja;

    struct Menu daftar[6] = {
        {"Bakso", 20000},
        {"Ayam Rica", 25000},
        {"Pempek", 15000},
        {"Kebab", 25000},
        {"Mineral Water", 5000},
        {"Sanger", 15000}
    };

    struct Keranjang cart[10];
    int jmlCart = 0;

    int pilihan, qty;
    int *ptr_pilihan = &pilihan; 
    char lanjut = 'y';

    // Input data pembeli
    printf("=== SELAMAT DATANG DI TEN COFFE ===\n");
    printf("Masukkan Nama Pembeli : ");
    scanf(" %[^\n]s", nama_pembeli); // 10. String
    printf("Masukkan Nomor Meja   : ");
    scanf("%d", &no_meja);

    // Panggil fungsi tampil menu
    tampilkanMenu(daftar, 6);

    // 5. Loops (While utama untuk pemesanan)
    while (lanjut == 'y' || lanjut == 'Y') {
        printf("\nPilih nomor menu (1-6): ");
        scanf("%d", ptr_pilihan); // Input dengan pointer

        // 4. Decision
        if (*ptr_pilihan >= 1 && *ptr_pilihan <= 6) {
            int idx = *ptr_pilihan - 1;
            printf("Masukkan jumlah porsi/gelas: ");
            scanf("%d", &qty);

            if (qty > 0) {
                tambahPesanan(cart, &jmlCart, daftar, idx, qty);
                printf("-> Berhasil ditambahkan ke keranjang!\n");
            } else {
                printf("-> Jumlah pesanan minimal 1!\n");
            }
        } else {
            printf("-> Pilihan menu tidak valid!\n");
        }

        // Validasi input y/n: Loop terus sampai user mengetik 'y', 'Y', 'n', atau 'N'
        while (1) {
            printf("Mau tambah menu lain? (y/n): ");
            scanf(" %c", &lanjut);
            
            if (lanjut == 'y' || lanjut == 'Y' || lanjut == 'n' || lanjut == 'N') {
                break; // Keluar dari loop validasi jika input benar
            } else {
                printf("-> Input tidak valid! Harap masukkan huruf 'y' atau 'n'.\n");
            }
        }
    }

    // Jika keranjang ada isinya, hitung dan cetak struk
    if (jmlCart > 0) {
        int hargaList[10];
        for(int i = 0; i < jmlCart; i++) {
            hargaList[i] = cart[i].subtotal;
        }

        int total_awal = hitungRekursif(hargaList, jmlCart); // Rekursif
        
        int total_akhir = total_awal;
        tambahPajak(&total_akhir); // Pointer pajak
        
        int pajak = total_akhir - total_awal;

        // Panggil fungsi cetak struk
        tampilkanStruk(myStore, nama_pembeli, no_meja, cart, jmlCart, total_awal, pajak, total_akhir);
    } else {
        printf("\nBelum ada pesanan yang dibuat.\n");
    }

    return 0;
}
