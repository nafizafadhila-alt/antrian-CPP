

#include <iostream>
#include <string>
#include <cstdio>
#include <ctime>
using namespace std;

// ============================================================
// NODE untuk Linked List (Riwayat Antrian)
// ============================================================
struct RiwayatNode {
    int    nomorAntrian;
    string nama;
    string jenis;       // "VIP" atau "Reguler"
    string status;      // "Dilayani" atau "Batal"
    RiwayatNode* next;
};

// ============================================================
// NODE untuk Priority Queue
// ============================================================
struct AntrianNode {
    int    nomorAntrian;
    string nama;
    int    prioritas;   // 1 = VIP (tinggi), 2 = Reguler (rendah)
    string jenis;
    AntrianNode* next;
};

// ============================================================
// LINKED LIST - Riwayat Antrian
// Kompleksitas: Insert O(1) | Tampil O(n)
// ============================================================
class RiwayatLinkedList {
private:
    RiwayatNode* head;
    int          jumlah;

public:
    RiwayatLinkedList() : head(NULL), jumlah(0) {}

    // Tambah riwayat di depan — O(1)
    void tambah(int nomor, string nama, string jenis, string status) {
        RiwayatNode* baru = new RiwayatNode();
        baru->nomorAntrian = nomor;
        baru->nama         = nama;
        baru->jenis        = jenis;
        baru->status       = status;
        baru->next         = head;
        head               = baru;
        jumlah++;
    }

    // Tampilkan seluruh riwayat — O(n)
    void tampilkan() {
        if (head == NULL) {
            cout << "  [Riwayat kosong]\n";
            return;
        }
        cout << "  +--------+---------------------+----------+----------+\n";
        cout << "  | No.    | Nama                | Jenis    | Status   |\n";
        cout << "  +--------+---------------------+----------+----------+\n";
        RiwayatNode* curr = head;
        while (curr != NULL) {
            printf("  | %-6d | %-19s | %-8s | %-8s |\n",
                   curr->nomorAntrian,
                   curr->nama.c_str(),
                   curr->jenis.c_str(),
                   curr->status.c_str());
            curr = curr->next;
        }
        cout << "  +--------+---------------------+----------+----------+\n";
        cout << "  Total riwayat: " << jumlah << " orang\n";
    }

    int getJumlah() { return jumlah; }

    ~RiwayatLinkedList() {
        RiwayatNode* curr = head;
        while (curr) {
            RiwayatNode* tmp = curr;
            curr = curr->next;
            delete tmp;
        }
    }
};

// ============================================================
// PRIORITY QUEUE - Antrian Tiket (VIP & Reguler)
// Implementasi: Sorted Linked List
// VIP (prioritas=1) selalu di depan Reguler (prioritas=2)
// Kompleksitas: Enqueue O(n) | Dequeue O(1) | Peek O(1)
// ============================================================
class PriorityQueue {
private:
    AntrianNode* head;
    int          ukuran;

public:
    PriorityQueue() : head(NULL), ukuran(0) {}

    bool kosong() { return head == NULL; }
    int  getUkuran() { return ukuran; }

    // Masukkan ke antrian sesuai prioritas — O(n)
    void enqueue(int nomor, string nama, int prioritas, string jenis) {
        AntrianNode* baru = new AntrianNode();
        baru->nomorAntrian = nomor;
        baru->nama         = nama;
        baru->prioritas    = prioritas;
        baru->jenis        = jenis;
        baru->next         = NULL;

        // Jika kosong atau prioritas lebih tinggi dari head
        if (head == NULL || prioritas < head->prioritas) {
            baru->next = head;
            head       = baru;
        } else {
            // Cari posisi yang tepat
            AntrianNode* curr = head;
            while (curr->next != NULL && curr->next->prioritas <= prioritas) {
                curr = curr->next;
            }
            baru->next  = curr->next;
            curr->next  = baru;
        }
        ukuran++;
    }

    // Ambil dari depan antrian — O(1)
    AntrianNode* dequeue() {
        if (kosong()) return NULL;
        AntrianNode* tmp = head;
        head = head->next;
        ukuran--;
        return tmp;
    }

    // Intip antrian terdepan — O(1)
    AntrianNode* peek() { return head; }

    // Tampilkan seluruh antrian — O(n)
    void tampilkan() {
        if (kosong()) {
            cout << "  [Antrian kosong]\n";
            return;
        }
        cout << "  +--------+---------------------+----------+\n";
        cout << "  | No.    | Nama                | Jenis    |\n";
        cout << "  +--------+---------------------+----------+\n";
        AntrianNode* curr = head;
        int urutan = 1;
        while (curr != NULL) {
            printf("  | %-6d | %-19s | %-8s |\n",
                   curr->nomorAntrian,
                   curr->nama.c_str(),
                   curr->jenis.c_str());
            curr = curr->next;
            urutan++;
        }
        cout << "  +--------+---------------------+----------+\n";
        cout << "  Total antrian: " << ukuran << " orang\n";
    }

    // Cari nomor antrian — O(n) (Linear Search)
    AntrianNode* cari(int nomor) {
        AntrianNode* curr = head;
        while (curr != NULL) {
            if (curr->nomorAntrian == nomor) return curr;
            curr = curr->next;
        }
        return NULL;
    }

    ~PriorityQueue() {
        AntrianNode* curr = head;
        while (curr) {
            AntrianNode* tmp = curr;
            curr = curr->next;
            delete tmp;
        }
    }
};

// ============================================================
// FUNGSI BANTUAN
// ============================================================
void cetakHeader() {
    cout << "\n";
    cout << "  +==============================================+\n";
    cout << "  |      SISTEM ANTRIAN TIKET / LOKET            |\n";
    cout << "  |   Struktur Data INF620109 — C++ Version      |\n";
    cout << "  +==============================================+\n";
    cout << "\n";
}

void cetakMenu() {
    cout << "\n  +---------------------------------+\n";
    cout << "  |           MENU UTAMA            |\n";
    cout << "  +---------------------------------+\n";
    cout << "  |  1. Ambil Nomor Antrian         |\n";
    cout << "  |  2. Panggil Antrian Berikutnya  |\n";
    cout << "  |  3. Tampilkan Antrian           |\n";
    cout << "  |  4. Cari Nomor Antrian          |\n";
    cout << "  |  5. Lihat Riwayat               |\n";
    cout << "  |  6. Tampilkan Analisis          |\n";
    cout << "  |  0. Keluar                      |\n";
    cout << "  +---------------------------------+\n";
    cout << "  Pilihan: ";
}

// ============================================================
// MAIN PROGRAM
// ============================================================
int main() {
    PriorityQueue    antrian;
    RiwayatLinkedList riwayat;

    int  counterVIP      = 0;
    int  counterReguler  = 0;
    int  totalDilayani   = 0;
    int  totalBatal      = 0;
    int  nomorUrut       = 1;

    cetakHeader();
    cout << "  Selamat datang di Sistem Antrian Tiket Loket!\n";

    int pilihan;
    do {
        cetakMenu();
        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {

        // -- 1. Ambil Nomor Antrian --------------------------
        case 1: {
            cout << "\n  Jenis antrian:\n";
            cout << "  1. VIP (Lansia / Prioritas Khusus)\n";
            cout << "  2. Reguler\n";
            cout << "  Pilih: ";
            int jenis; cin >> jenis; cin.ignore();
            if (jenis != 1 && jenis != 2) {
                cout << "  [!] Pilihan tidak valid.\n";
                break;
            }

            cout << "  Masukkan nama: ";
            string nama; getline(cin, nama);

            int prioritas;
            string jenisStr;
            if (jenis == 1) {
                prioritas = 1;
                jenisStr  = "VIP";
                counterVIP++;
            } else {
                prioritas = 2;
                jenisStr  = "Reguler";
                counterReguler++;
            }

            antrian.enqueue(nomorUrut, nama, prioritas, jenisStr);

            cout << "\n  +==========================+\n";
            printf("  |  Nomor Antrian : %-7d|\n", nomorUrut);
            printf("  |  Nama          : %-7s|\n", nama.substr(0,7).c_str());
            printf("  |  Jenis         : %-7s|\n", jenisStr.c_str());
            cout << "  +==========================+\n";
            cout << "  Posisi dalam antrian: " << antrian.getUkuran() << "\n";

            nomorUrut++;
            break;
        }

        // -- 2. Panggil Antrian Berikutnya -------------------
        case 2: {
            if (antrian.kosong()) {
                cout << "\n  [!] Antrian kosong, tidak ada yang dipanggil.\n";
                break;
            }
            AntrianNode* node = antrian.dequeue();
            cout << "\n  >>> MEMANGGIL <<<\n";
            printf("  Nomor : %d\n", node->nomorAntrian);
            printf("  Nama  : %s\n", node->nama.c_str());
            printf("  Jenis : %s\n", node->jenis.c_str());
            cout << "  Silakan menuju ke loket!\n";

            riwayat.tambah(node->nomorAntrian, node->nama, node->jenis, "Dilayani");
            totalDilayani++;

            cout << "  Sisa antrian: " << antrian.getUkuran() << "\n";
            delete node;
            break;
        }

        // -- 3. Tampilkan Antrian -----------------------------
        case 3: {
            cout << "\n  -- Antrian Saat Ini --\n";
            antrian.tampilkan();
            break;
        }

        // -- 4. Cari Nomor Antrian ----------------------------
        case 4: {
            cout << "\n  Masukkan nomor antrian yang dicari: ";
            int cariNomor; cin >> cariNomor; cin.ignore();
            AntrianNode* hasil = antrian.cari(cariNomor);
            if (hasil) {
                cout << "  [OK] Ditemukan!\n";
                printf("  Nomor : %d | Nama : %s | Jenis : %s\n",
                       hasil->nomorAntrian, hasil->nama.c_str(), hasil->jenis.c_str());
            } else {
                cout << "  [XX] Nomor antrian " << cariNomor << " tidak ditemukan dalam antrian.\n";
            }
            break;
        }

        // -- 5. Riwayat ---------------------------------------
        case 5: {
            cout << "\n  -- Riwayat Antrian --\n";
            riwayat.tampilkan();
            break;
        }

        // -- 6. Analisis Kompleksitas --------------------------
        case 6: {
            cout << "\n  -- Analisis Kompleksitas Algoritma --\n\n";
            cout << "  Struktur Data 1 : Priority Queue (Sorted Linked List)\n";
            cout << "  +--------------+----------------+\n";
            cout << "  | Operasi      | Kompleksitas   |\n";
            cout << "  +--------------+----------------+\n";
            cout << "  | Enqueue      | O(n)           |\n";
            cout << "  | Dequeue      | O(1)           |\n";
            cout << "  | Peek         | O(1)           |\n";
            cout << "  | Search       | O(n)           |\n";
            cout << "  +--------------+----------------+\n\n";
            cout << "  Struktur Data 2 : Linked List (Riwayat)\n";
            cout << "  +--------------+----------------+\n";
            cout << "  | Operasi      | Kompleksitas   |\n";
            cout << "  +--------------+----------------+\n";
            cout << "  | Insert Head  | O(1)           |\n";
            cout << "  | Tampilkan    | O(n)           |\n";
            cout << "  +--------------+----------------+\n\n";
            cout << "  -- Statistik Sesi --\n";
            printf("  Total antrian masuk : %d\n", nomorUrut - 1);
            printf("  Antrian VIP         : %d\n", counterVIP);
            printf("  Antrian Reguler     : %d\n", counterReguler);
            printf("  Sudah dilayani      : %d\n", totalDilayani);
            printf("  Antrian tersisa     : %d\n", antrian.getUkuran());
            break;
        }

        case 0:
            cout << "\n  Terima kasih telah menggunakan Sistem Antrian!\n\n";
            break;

        default:
            cout << "  [!] Pilihan tidak valid.\n";
        }

    } while (pilihan != 0);

    return 0;
}
