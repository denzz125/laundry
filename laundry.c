/* laundry.h - header bersama Aplikasi Laundry
 * Pemilik: Anggota 3. Setiap perubahan wajib disepakati ketiga anggota.
 * Nama modul mengikuti Daftar Modul pada laporan. */
#ifndef LAUNDRY_H
#define LAUNDRY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

/* ===== Konstanta dari laporan ===== */
#define KUOTA_REGULAR 20      /* batas transaksi per hari untuk Regular */
#define BATAS_PADAT 100       /* kg per hari, estimasi Regular jadi 4 hari */
#define BATAS_DISKON 5        /* kg, diskon 5% Non Member bila > 5 */
#define JAM_BUKA 7
#define JAM_TUTUP 21
#define BIAYA_MEMBER 20000

/* ===== Konstanta tambahan kesepakatan tim ===== */
#define FILE_DATA "data.txt"
#define FILE_MEMBER "member.txt"
#define FILE_TEMP "data.tmp"
#define KAPASITAS_AWAL 50
#define HARI_REGULAR 3
#define HARI_REGULAR_PADAT 4
#define JAM_EXPRESS 24
#define JAM_EXPRESS_KILAT 8
#define DURASI_MEMBER 30
#define KELIPATAN_GRATIS 5
#define PANJANG_BARIS 512
#define JUMLAH_KOLOM_DATA 16
#define JUMLAH_KOLOM_MEMBER 6

/* Panjang buffer string, termasuk '\0' */
#define LEN_ID 8
#define LEN_NAMA 25
#define LEN_TELP 14
#define LEN_PAKET 14
#define LEN_JENIS 16
#define LEN_BAYAR 12
#define LEN_WAKTU 17          /* DD-MM-YYYY HH:MM */
#define LEN_TANGGAL 11        /* DD-MM-YYYY */
#define LEN_MEMBER 7          /* None / Member */
#define LEN_STATUS_GB 12      /* Aktif / Tidak Aktif */
#define LEN_INPUT 64          /* buffer baca keyboard */

/* Nilai string baku: selalu pakai konstanta ini */
#define STR_LUNAS "Lunas"
#define STR_BELUM_LUNAS "Belum Lunas"
#define STR_NONE "None"
#define STR_MEMBER "Member"
#define STR_AKTIF "Aktif"
#define STR_TIDAK_AKTIF "Tidak Aktif"

/* Format file: dipakai bersama oleh pembaca dan penulis file */
#define HEADER_DATA "ID|Nama|NoTelepon|Paket|Jenis|Berat|TarifPerKg|PersenDiskon|Biaya|StatusBayar|WaktuMasuk|Estimasi|StatusMembership|MulaiMember|AkhirMember|AwalRantai"
#define HEADER_MEMBER "NoTelepon|TanggalBayar|Biaya|MulaiMember|AkhirMember|AwalRantai"
#define FORMAT_TULIS_DATA "%s|%s|%s|%s|%s|%d|%d|%d|%lld|%s|%s|%s|%s|%s|%s|%s\n"
#define FORMAT_TULIS_MEMBER "%s|%s|%d|%s|%s|%s\n"

/* Tabel tetap: didefinisikan sekali di main.c */
extern const char NAMA_PAKET[3][LEN_PAKET];   /* indeks = kodePaket - 1 */
extern const char NAMA_JENIS[2][LEN_JENIS];   /* indeks = kodeJenis - 1 */
extern const int TARIF[3][2];                 /* [kodePaket-1][kodeJenis-1] */

/* ===== Struktur data (sesuai laporan) ===== */
typedef struct {
    char ID[LEN_ID];
    char nama[LEN_NAMA];
    char noTelepon[LEN_TELP];
    char paket[LEN_PAKET];
    char jenis[LEN_JENIS];
    int berat;
    int tarifPerKg;
    int persenDiskon;
    long long biaya;
    char statusBayar[LEN_BAYAR];
    char waktuMasuk[LEN_WAKTU];
    char estimasi[LEN_WAKTU];
    char statusMembership[LEN_MEMBER];
    char mulaiMember[LEN_TANGGAL];
    char akhirMember[LEN_TANGGAL];
    char awalRantai[LEN_TANGGAL];
} Transaksi;

typedef struct {
    char noTelepon[LEN_TELP];
    char tanggalBayar[LEN_TANGGAL];
    int biaya;
    char mulaiMember[LEN_TANGGAL];
    char akhirMember[LEN_TANGGAL];
    char awalRantai[LEN_TANGGAL];
} Membership;

typedef struct {
    int jumlahTransaksi;
    int totalBerat;
    int transaksiDiskon;
    long long pendapatanMembership;
    long long totalPendapatan;
    long long pendapatanDiterima;
    long long pendapatanBelumLunas;
} DataRekap;

typedef struct {
    char noTelepon[LEN_TELP];
    char nama[LEN_NAMA];
    int jumlahTransaksi;
    int totalBerat;
    long long totalBiaya;
    long long totalBelumLunas;
    char statusMember[LEN_STATUS_GB];
} GroupBy;

/* ===== Anggota 1: Input Transaksi & Perhitungan (input.c) ===== */
void tambahKeDataTxt(Transaksi t);                                        /* 7 */
bool validasiNama(char nama[]);                                           /* 13 */
bool validasiNomor(const char teleponMentah[], char teleponDigit[]);      /* 14 */
bool validasiPilihan(int pilihan, int maks);                              /* 15 */
bool validasiBerat(int berat);                                            /* 16 */
void inputData(Transaksi **data, int *n, int *kapData,
               const Membership member[], int m);                         /* 17 */
void inputDataPelanggan(char nama[], char telepon[], int *kodePaket,
                        int *kodeJenis, int *berat);                      /* 18 */
bool cekKuota(const Transaksi data[], int n, const char tanggal[],
              const char paket[]);                                        /* 19 */
bool gantiPaket(int *kodePaket);                                          /* 20 */
int ambilTarif(const char paket[], const char jenis[]);                   /* 22 */
int tentukanDiskon(const char statusMembership[], int berat,
                   int nomorRantai);                                      /* 24 */
long long hitungBiayaAwal(int berat, int tarif);                          /* 25 */
long long hitungBiayaAkhir(long long biayaAwal, int persenDiskon);        /* 26 */
bool cekKepadatan(const Transaksi data[], int n, const char tanggal[],
                  int beratBaru, int abaikan);                            /* 27 */
void hitungEstimasi(const char waktuMasuk[], const char paket[], bool padat,
                    char estimasi[]);                                     /* 28 */
void hitungEstimasiRegular(const char waktuMulai[], bool padat,
                           char estimasi[]);                              /* 29 */
void hitungEstimasiJamOperasional(const char waktuMulai[], int durasiJam,
                                  char estimasi[]);                       /* 30 */
void buatID(const Transaksi data[], int n, char id[]);                    /* 31 */
void tambahKeArray(Transaksi **data, int *n, int *kapData, Transaksi baru); /* 32 */

/* ===== Anggota 2: Update Data & Membership (update.c, tanggal.c) ===== */
void bacaMemberTxt(Membership **member, int *m, int *kapMember);          /* 6 */
void simpanPerubahan(const Transaksi data[], int n);                      /* 8 */
void tambahKeMemberTxt(Membership baris);                                 /* 9 */
void ambilWaktu(char waktu[]);                                            /* 10 */
void tambahHari(const char tanggal[], int jumlahHari, char hasil[]);      /* 11 */
int bandingkanTanggal(const char a[], const char b[]);                    /* 12 */
void cekStatusMembership(const Membership member[], int m, const char telepon[],
                         const char tanggal[], char statusMembership[],
                         char mulaiMember[], char akhirMember[],
                         char awalRantai[]);                              /* 21 */
int hitungNomorRantai(const Transaksi data[], int batas, const char telepon[],
                      const char awalRantai[]);                           /* 23 */
void updateData(Transaksi data[], int n, Membership **member, int *m,
                int *kapMember);                                          /* 33 */
int cariID(const Transaksi data[], int n, const char id[]);               /* 34 */
void updateBerdasarkanID(Transaksi data[], int n);                        /* 35 */
void hitungUlangTransaksi(Transaksi *t, const Transaksi data[], int n,
                          int indeks);                                    /* 36 */
void updateMembership(const Transaksi data[], int n, Membership **member,
                      int *m, int *kapMember);                            /* 37 */
bool cariNomor(const Transaksi data[], int n, const char telepon[]);      /* 38 */
int cariMemberTerakhir(const Membership member[], int m,
                       const char telepon[]);                             /* 39 */
void hitungPeriodeMember(const Membership member[], int indeksTerakhir,
                         const char hariIni[], char mulai[], char akhir[],
                         char awalRantai[]);                              /* 40 */
bool statusMembershipAktif(const Membership member[], int m,
                           const char telepon[], const char tanggal[]);   /* 54 */

/* ===== Anggota 3: Kerangka & Show Data (main.c, show.c) ===== */
void menuUtama(void);                                                     /* 1 */
void bersihkanLayar(void);                                                /* 2 */
int bacaInputAngka(const char prompt[]);                                  /* 3 */
void exitProgram(Transaksi **data, Membership **member);                  /* 4 */
void bacaDataTxt(Transaksi **data, int *n, int *kapData);                 /* 5 */
void showData(const Transaksi data[], int n, const Membership member[],
              int m);                                                     /* 41 */
void headerTabel(void);                                                   /* 42 */
void tampilkanBarisTransaksi(Transaksi t);                                /* 43 */
void tampilkanSeluruhData(const Transaksi data[], int n);                 /* 44 */
bool cocokkanKondisi(Transaksi t, int kondisi, const char nilai[]);       /* 45 */
void tampilkanBerdasarkanKondisi(const Transaksi data[], int n);          /* 46 */
int hitungTotalBerat(const Transaksi data[], int n);                      /* 47 */
int hitungTransaksiDiskon(const Transaksi data[], int n);                 /* 48 */
long long hitungPendapatanMembership(const Membership member[], int m);   /* 49 */
long long hitungPendapatanLaundry(const Transaksi data[], int n,
                                  const char statusBayar[]);              /* 50 */
void hitungRekap(const Transaksi data[], int n, const Membership member[],
                 int m, DataRekap *rekap);                                /* 51 */
void tampilkanRekap(DataRekap rekap);                                     /* 52 */
void kelompokkanPerNomor(const Transaksi data[], int n,
                         const Membership member[], int m,
                         GroupBy **grup, int *jumlahGrup);                /* 53 */
void tampilkanPerNomor(const GroupBy grup[], int jumlahGrup);             /* 55 */
#endif
/* main.c - Anggota 3: program utama, menu utama, baca data.txt, keluar */
#include "laundry.h"

/* tabel tetap, didefinisikan sekali di sini */
const char NAMA_PAKET[3][LEN_PAKET] = {"Regular", "Express", "Express Kilat"};
const char NAMA_JENIS[2][LEN_JENIS] = {"Cuci Kering", "Layanan Lengkap"};
const int TARIF[3][2] = {{7000, 9000}, {12000, 15000}, {15000, 18000}};

/* fungsi bantu: menahan layar supaya hasil menu sempat terbaca */
static void tungguEnter(void) {
    char bufEnter[LEN_INPUT]="";

    printf("\nTekan Enter untuk kembali ke menu...");
    if(fgets(bufEnter, LEN_INPUT, stdin)!=NULL) {
        //buang sisa baris bila masukan lebih panjang dari buffer
        while(strchr(bufEnter, '\n')==NULL && fgets(bufEnter, LEN_INPUT, stdin)!=NULL) {
        }
    }
}

/* 1. menuUtama */
void menuUtama(void) {
    printf("====================================================================================================\n");
    printf("MENU PENGELOLAAN DATA LAUNDRY\n");
    printf("====================================================================================================\n");
    printf("1. Input Data\n");
    printf("2. Update Data\n");
    printf("3. Show Data\n");
    printf("4. Keluar Program\n");
    printf("====================================================================================================\n");
}

/* 2. bersihkanLayar */
void bersihkanLayar(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* 3. bacaInputAngka */
int bacaInputAngka(const char prompt[]) {
    char buffer[LEN_INPUT]="";
    char *akhir=NULL;
    long hasil=0;
    int c=0;

    printf("%s", prompt);
    if(fgets(buffer, LEN_INPUT, stdin)==NULL) {
        return -1;
    }

    //baris lebih panjang dari buffer, sisa masukan dibuang
    if(strchr(buffer, '\n')==NULL && strlen(buffer)==LEN_INPUT-1) {
        while((c=getchar())!='\n' && c!=EOF) {
        }
    }
    buffer[strcspn(buffer, "\r\n")]='\0';

    if(buffer[0]=='\0') {
        return -1;
    }

    hasil=strtol(buffer, &akhir, 10);
    if(akhir==buffer || *akhir!='\0' || hasil<0 || hasil>2147483647L) {
        return -1;
    }
    return (int)hasil;
}

/* 4. exitProgram */
void exitProgram(Transaksi **data, Membership **member) {
    printf("Terima kasih, program selesai.\n");
    free(*data);
    *data=NULL;
    free(*member);
    *member=NULL;
}

/* 5. bacaDataTxt */
void bacaDataTxt(Transaksi **data, int *n, int *kapData) {
    FILE *fp=NULL;
    char barisFile[PANJANG_BARIS]="";
    char *kolom[JUMLAH_KOLOM_DATA]={NULL};
    char *posisi=NULL;
    int i=0;
    Transaksi *sementara=NULL;

    *n=0;
    *kapData=KAPASITAS_AWAL;
    *data=malloc(sizeof(Transaksi)*(*kapData));
    if(*data==NULL) {
        printf("Memori tidak cukup.\n");
        exit(1);
    }

    //file belum ada, buat file baru berisi header
    fp=fopen(FILE_DATA, "r");
    if(fp==NULL) {
        fp=fopen(FILE_DATA, "w");
        if(fp!=NULL) {
            fprintf(fp, "%s\n", HEADER_DATA);
            fclose(fp);
        }
        return;
    }

    //lewati baris header
    if(fgets(barisFile, PANJANG_BARIS, fp)==NULL) {
        fclose(fp);
        return;
    }

    while(fgets(barisFile, PANJANG_BARIS, fp)!=NULL) {
        barisFile[strcspn(barisFile, "\r\n")]='\0';
        if(barisFile[0]=='\0') {
            continue;
        }

        //pecah kolom dengan strchr, kolom kosong tetap dihitung
        kolom[0]=barisFile;
        posisi=barisFile;
        for(i=1; i<JUMLAH_KOLOM_DATA; i++) {
            posisi=strchr(posisi, '|');
            if(posisi==NULL) {
                break;
            }
            *posisi='\0';
            posisi++;
            kolom[i]=posisi;
        }
        //jumlah kolom kurang, baris dilewati
        if(i<JUMLAH_KOLOM_DATA) {
            continue;
        }

        //array penuh, kapasitas dilipatgandakan
        if(*n==*kapData) {
            sementara=realloc(*data, sizeof(Transaksi)*(*kapData)*2);
            if(sementara==NULL) {
                printf("Memori tidak cukup.\n");
                fclose(fp);
                exit(1);
            }
            *data=sementara;
            *kapData=(*kapData)*2;
        }

        snprintf((*data)[*n].ID, LEN_ID, "%s", kolom[0]);
        snprintf((*data)[*n].nama, LEN_NAMA, "%s", kolom[1]);
        snprintf((*data)[*n].noTelepon, LEN_TELP, "%s", kolom[2]);
        snprintf((*data)[*n].paket, LEN_PAKET, "%s", kolom[3]);
        snprintf((*data)[*n].jenis, LEN_JENIS, "%s", kolom[4]);
        (*data)[*n].berat=atoi(kolom[5]);
        (*data)[*n].tarifPerKg=atoi(kolom[6]);
        (*data)[*n].persenDiskon=atoi(kolom[7]);
        (*data)[*n].biaya=atoll(kolom[8]);
        snprintf((*data)[*n].statusBayar, LEN_BAYAR, "%s", kolom[9]);
        snprintf((*data)[*n].waktuMasuk, LEN_WAKTU, "%s", kolom[10]);
        snprintf((*data)[*n].estimasi, LEN_WAKTU, "%s", kolom[11]);
        snprintf((*data)[*n].statusMembership, LEN_MEMBER, "%s", kolom[12]);
        snprintf((*data)[*n].mulaiMember, LEN_TANGGAL, "%s", kolom[13]);
        snprintf((*data)[*n].akhirMember, LEN_TANGGAL, "%s", kolom[14]);
        snprintf((*data)[*n].awalRantai, LEN_TANGGAL, "%s", kolom[15]);
        *n=*n+1;
    }

    fclose(fp);
}

/* program utama */
int main() {
    Transaksi *data=NULL;
    int n=0, kapData=0;
    Membership *member=NULL;
    int m=0, kapMember=0;
    int pilihan=0;
    bool jalan=true;

    //muat data dari file
    bacaDataTxt(&data, &n, &kapData);
    bacaMemberTxt(&member, &m, &kapMember);

    while(jalan) {
        bersihkanLayar();
        menuUtama();
        pilihan=bacaInputAngka("Pilih Menu: ");

        if(pilihan==1) {
            bersihkanLayar();
            inputData(&data, &n, &kapData, member, m);
            tungguEnter();
        } else if(pilihan==2) {
            updateData(data, n, &member, &m, &kapMember);
        } else if(pilihan==3) {
            showData(data, n, member, m);
        } else if(pilihan==4) {
            exitProgram(&data, &member);
            jalan=false;
        } else {
            //masukan habis (EOF) tidak bisa dipilih ulang, program berhenti
            if(feof(stdin)) {
                exitProgram(&data, &member);
                jalan=false;
            } else {
                printf("Pilihan tidak valid, masukkan angka 1 sampai 4.\n");
                tungguEnter();
            }
        }
    }

    return 0;
}

/* input.c - Fitur Input Transaksi & Perhitungan (Menu 1)
 * Pemilik : zainum
 * Modul   : 7, 13-20, 22, 24-32 
 * Acuan   : laundry.h 
 */

static void bacaTeks(const char prompt[], char buf[], int ukuran)
{
    int c = 0;
    size_t panjang = 0;

    printf("%s", prompt);
    if (fgets(buf, ukuran, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    panjang = strlen(buf);
    if (panjang > 0 && buf[panjang - 1] == '\n') {
        buf[panjang - 1] = '\0';
    } else {
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
}

/* 7. tambahDataFile */
void tambahDataFile(Transaksi t)
{
    FILE *fp = fopen(FILE_DATA, "a");

    if (fp == NULL) {
        printf("Gagal membuka %s untuk ditambah.\n", FILE_DATA);
        return;
    }
    fprintf(fp, FORMAT_TULIS_DATA,
            t.ID, t.nama, t.noTelepon, t.paket, t.jenis,
            t.berat, t.tarifPerKg, t.persenDiskon, t.biaya,
            t.statusBayar, t.waktuMasuk, t.estimasi,
            t.statusMembership, t.mulaiMember, t.akhirMember, t.awalRantai);
    fclose(fp);
}

/* 13. validNama */
bool validNama(char nama[])
{
    int awal = 0;
    int akhir = (int)strlen(nama) - 1;
    int panjang = 0;
    int i = 0;

    /* 1. buang spasi di awal dan akhir */
    while (nama[awal] == ' ' || nama[awal] == '\t' ||
           nama[awal] == '\n' || nama[awal] == '\r') {
        awal++;
    }
    while (akhir >= awal && (nama[akhir] == ' ' || nama[akhir] == '\t' ||
                             nama[akhir] == '\n' || nama[akhir] == '\r')) {
        akhir--;
    }
    panjang = akhir - awal + 1;
    if (panjang < 0) {
        panjang = 0;
    }
    memmove(nama, nama + awal, (size_t)panjang);
    nama[panjang] = '\0';

    /* 2-3. tidak boleh kosong, maksimal 24 karakter */
    if (panjang == 0 || panjang > LEN_NAMA - 1) {
        return false;
    }

    /* 4. ganti '|' dengan '/' agar format file tidak rusak */
    for (i = 0; i < panjang; i++) {
        if (nama[i] == '|') {
            nama[i] = '/';
        }
    }
    return true;
}

/* 14. validTelepon */
bool validTelepon(const char teleponMentah[], char teleponDigit[])
{
    int i = 0;
    int jumlahDigit = 0;
    int salin = 0;

    for (i = 0; teleponMentah[i] != '\0'; i++) {
        if (teleponMentah[i] >= '0' && teleponMentah[i] <= '9') {
            if (salin < LEN_TELP - 1) {          /* maksimal 13 digit disalin */
                teleponDigit[salin] = teleponMentah[i];
                salin++;
            }
            jumlahDigit++;                       /* semua digit tetap dihitung */
        }
    }
    teleponDigit[salin] = '\0';
    return jumlahDigit >= 1 && jumlahDigit <= LEN_TELP - 1;
}

/* 15. validPilihan */
bool validPilihan(int pilihan, int maks)
{
    return pilihan >= 1 && pilihan <= maks;
}

/* 16. validBerat  */
bool validBerat(int berat)
{
    return berat >= 1;
}

/* 17. inputData */
void inputData(Transaksi **data, int *n, int *kapData,
               const Membership member[], int m)
{
    int jumlah = -1;
    int i = 0;
    int berhasil = 0;
    Transaksi baru;
    int kodePaket = 0;
    int kodeJenis = 0;
    char tanggal[LEN_TANGGAL] = "";
    int nomorRantai = 0;
    long long biayaAwal = 0;
    bool padat = false;

    printf("INPUT DATA\n\n");

    /*  jumlah transaksi minimal 1 */
    jumlah = bacaAngka("Jumlah transaksi: ");
    while (jumlah < 1) {
        printf("Jumlah transaksi harus berupa angka minimal 1.\n");
        jumlah = bacaAngka("Jumlah transaksi: ");
    }

    /* proses tiap transaksi */
    for (i = 1; i <= jumlah; i++) {
        memset(&baru, 0, sizeof(baru));
        printf("\n--- Transaksi ke-%d ---\n", i);

        /* data pelanggan yang sudah valid */
        inputDataPelanggan(baru.nama, baru.noTelepon, &kodePaket, &kodeJenis,
                           &baru.berat);
        strcpy(baru.paket, NAMA_PAKET[kodePaket - 1]);
        strcpy(baru.jenis, NAMA_JENIS[kodeJenis - 1]);

        /* waktu masuk dan tanggalnya */
        ambilWaktuSekarang(baru.waktuMasuk);
        strncpy(tanggal, baru.waktuMasuk, 10);
        tanggal[10] = '\0';

        /* kuota harian Regular */
        if (kuotaPenuh(*data, *n, tanggal, baru.paket)) {
            printf("Kuota paket Regular untuk tanggal %s sudah penuh (%d transaksi).\n",
                   tanggal, KUOTA_REGULAR);
            printf("Paket Express dan Express Kilat tetap dapat diterima.\n");
            if (!tawarkanGantiPaket(&kodePaket)) {
                printf("Transaksi dibatalkan.\n");
                continue;
            }
            strcpy(baru.paket, NAMA_PAKET[kodePaket - 1]);
        }

        /* snapshot membership pada tanggal WaktuMasuk */
        tentukanMembership(member, m, baru.noTelepon, tanggal,
                           baru.statusMembership, baru.mulaiMember,
                           baru.akhirMember, baru.awalRantai);

        /* tarif dan biaya awal */
        baru.tarifPerKg = getTarif(baru.paket, baru.jenis);
        biayaAwal = hitungBiayaAwal(baru.berat, baru.tarifPerKg);

        /* nomor rantai, diskon, biaya akhir */
        nomorRantai = 0;
        if (strcmp(baru.statusMembership, STR_MEMBER) == 0) {
            nomorRantai = hitungNomorRantai(*data, *n, baru.noTelepon,
                                            baru.awalRantai);
        }
        baru.persenDiskon = tentukanPersenDiskon(baru.statusMembership,
                                                 baru.berat, nomorRantai);
        baru.biaya = hitungBiayaAkhir(biayaAwal, baru.persenDiskon);

        /* kepadatan dan estimasi */
        padat = cekKepadatanHarian(*data, *n, tanggal, baru.berat, -1);
        hitungEstimasi(baru.waktuMasuk, baru.paket, padat, baru.estimasi);

        /* ID, status bayar, simpan ke array dan file */
        buatID(*data, *n, baru.ID);
        strcpy(baru.statusBayar, STR_BELUM_LUNAS);
        tambahKeArray(data, n, kapData, baru);
        tambahDataFile(baru);
        berhasil++;

        printf("Tersimpan: %s | Diskon %d%%%s | Biaya %lld | Estimasi %s\n",
               baru.ID, baru.persenDiskon,
               (strcmp(baru.statusMembership, STR_MEMBER) == 0) ? " (Member)" : "",
               baru.biaya, baru.estimasi);
    }

    /* hasil */
    printf("\n%d data berhasil ditambahkan.\n", berhasil);
}

/* 18. inputDataPelanggan */
void inputDataPelanggan(char nama[], char telepon[], int *kodePaket,
                        int *kodeJenis, int *berat)
{
    char bufNama[LEN_INPUT] = "";
    char bufTelepon[LEN_INPUT] = "";
    bool valid = false;

    do {
        valid = true;

        /* baca seluruh masukan */
        bacaTeks("Nama          : ", bufNama, LEN_INPUT);
        bacaTeks("Nomor Telepon : ", bufTelepon, LEN_INPUT);
        printf("Paket         : 1. Regular  2. Express  3. Express Kilat\n");
        *kodePaket = bacaAngka("Pilih Paket   : ");
        printf("Jenis Layanan : 1. Cuci Kering  2. Layanan Lengkap\n");
        *kodeJenis = bacaAngka("Pilih Jenis   : ");
        *berat = bacaAngka("Berat (kg)    : ");

        /* periksa tiap aturan dan cetak pesan untuk yang dilanggar */
        if (!validNama(bufNama)) {
            if (bufNama[0] == '\0') {
                printf("Nama tidak boleh kosong.\n");
            } else {
                printf("Nama maksimal %d karakter.\n", LEN_NAMA - 1);
            }
            valid = false;
        }
        if (!validTelepon(bufTelepon, telepon)) {
            printf("Nomor telepon harus 1 sampai %d digit.\n", LEN_TELP - 1);
            valid = false;
        }
        if (!validPilihan(*kodePaket, 3)) {
            printf("Paket harus 1 sampai 3.\n");
            valid = false;
        }
        if (!validPilihan(*kodeJenis, 2)) {
            printf("Jenis layanan harus 1 atau 2.\n");
            valid = false;
        }
        if (!validBerat(*berat)) {
            printf("Berat minimal 1 kg.\n");
            valid = false;
        }

        /* ulangi bila ada yang tidak valid */
        if (!valid) {
            printf("Silakan masukkan data kembali.\n\n");
        }
    } while (!valid);

    strcpy(nama, bufNama);
}

/*  19. kuotaPenuh */
bool kuotaPenuh(const Transaksi data[], int n, const char tanggal[],
                const char paket[])
{
    int jumlah = 0;
    int i = 0;

    /* hanya Regular yang dibatasi */
    if (strcmp(paket, NAMA_PAKET[0]) != 0) {
        return false;
    }
    /* 2. hitung transaksi semua paket pada tanggal yang sama */
    for (i = 0; i < n; i++) {
        if (strncmp(data[i].waktuMasuk, tanggal, 10) == 0) {
            jumlah++;
        }
    }
    /* transaksi baru akan menjadi ke-21 atau lebih */
    return jumlah >= KUOTA_REGULAR;
}

/*  20. tawarkanGantiPaket  */
bool tawarkanGantiPaket(int *kodePaket)
{
    char jawaban[LEN_INPUT] = "";
    int kode = 0;

    /* ulangi sampai jawaban Y/y atau N/n */
    while (true) {
        bacaTeks("Ganti paket? (Y/N): ", jawaban, LEN_INPUT);
        if (strlen(jawaban) == 1 &&
            (jawaban[0] == 'Y' || jawaban[0] == 'y' ||
             jawaban[0] == 'N' || jawaban[0] == 'n')) {
            break;
        }
        printf("Jawab dengan Y atau N.\n");
    }

    /* N: transaksi dibatalkan oleh pemanggil */
    if (jawaban[0] == 'N' || jawaban[0] == 'n') {
        return false;
    }

    /* Y: pilih Express atau Express Kilat */
    printf("Pilih paket pengganti: 2. Express  3. Express Kilat\n");
    kode = bacaAngka("Pilih Paket   : ");
    while (!validPilihan(kode, 3) || kode < 2) {
        printf("Paket pengganti harus 2 atau 3.\n");
        kode = bacaAngka("Pilih Paket   : ");
    }

    /* simpen kode */
    *kodePaket = kode;
    return true;
}

/* 22. getTarif */
int getTarif(const char paket[], const char jenis[])
{
    int iPaket = -1;
    int iJenis = -1;
    int i = 0;

    for (i = 0; i < 3; i++) {
        if (strcmp(paket, NAMA_PAKET[i]) == 0) {
            iPaket = i;
        }
    }
    for (i = 0; i < 2; i++) {
        if (strcmp(jenis, NAMA_JENIS[i]) == 0) {
            iJenis = i;
        }
    }
    if (iPaket == -1 || iJenis == -1) {
        return 0;                                /* kombinasi tidak dikenal */
    }
    return TARIF[iPaket][iJenis];
}

/* 24. tentukanPersenDiskon */
int tentukanPersenDiskon(const char statusMembership[], int berat,
                         int nomorRantai)
{
    if (strcmp(statusMembership, STR_MEMBER) == 0) {
        if (nomorRantai > 0 && nomorRantai % KELIPATAN_GRATIS == 0) {
            return 100;                          /* 1. gratis */
        }
        return 10;                               /* 2. member */
    }
    if (berat > BATAS_DISKON) {
        return 5;                                /* 3. non member > 5 kg */
    }
    return 0;                                    /* 4. lainnya */
}

/*  25. hitungBiayaAwal  */
long long hitungBiayaAwal(int berat, int tarif)
{
    return (long long)berat * tarif;
}

/* 26. hitungBiayaAkhir */
long long hitungBiayaAkhir(long long biayaAwal, int persenDiskon)
{
    return biayaAwal * (100 - persenDiskon) / 100;
}

/* 27. cekKepadatanHarian */
bool cekKepadatanHarian(const Transaksi data[], int n, const char tanggal[],
                        int beratBaru, int abaikan)
{
    int total = beratBaru;                       /* 1. transaksi ini sudah ikut */
    int i = 0;

    for (i = 0; i < n; i++) {
        if (i != abaikan && strncmp(data[i].waktuMasuk, tanggal, 10) == 0) {
            total += data[i].berat;
        }
    }
    return total > BATAS_PADAT;
}

/* 28. hitungEstimasi */
void hitungEstimasi(const char waktuMasuk[], const char paket[], bool padat,
                    char estimasi[])
{
    char tanggalMasuk[LEN_TANGGAL] = "";
    int jam = 0;
    char tanggalMulai[LEN_TANGGAL] = "";
    char waktuMulai[LEN_WAKTU] = "";

    strncpy(tanggalMasuk, waktuMasuk, 10);
    tanggalMasuk[10] = '\0';
    jam = atoi(waktuMasuk + 11);                 /* "DD-MM-YYYY HH:MM" */

    /*  tentukan waktu mulai ngitung (WaktuMasuk tidak diubah) */
    if (jam < JAM_BUKA) {
        snprintf(waktuMulai, LEN_WAKTU, "%s %02d:00", tanggalMasuk, JAM_BUKA);
    } else if (jam >= JAM_TUTUP) {
        tambahHari(tanggalMasuk, 1, tanggalMulai);
        snprintf(waktuMulai, LEN_WAKTU, "%s %02d:00", tanggalMulai, JAM_BUKA);
    } else {
        strncpy(waktuMulai, waktuMasuk, LEN_WAKTU - 1);
        waktuMulai[LEN_WAKTU - 1] = '\0';
    }

    /* pilih perhitungan menurut paket */
    if (strcmp(paket, NAMA_PAKET[0]) == 0) {
        hitungEstimasiRegular(waktuMulai, padat, estimasi);
    } else if (strcmp(paket, NAMA_PAKET[1]) == 0) {
        hitungEstimasiJamOperasional(waktuMulai, JAM_EXPRESS, estimasi);
    } else {
        hitungEstimasiJamOperasional(waktuMulai, JAM_EXPRESS_KILAT, estimasi);
    }
}

/*  29. hitungEstimasiRegular  */
void hitungEstimasiRegular(const char waktuMulai[], bool padat,
                           char estimasi[])
{
    struct tm tmMulai = {0};
    int durasiHari = padat ? HARI_REGULAR_PADAT : HARI_REGULAR;

    sscanf(waktuMulai, "%d-%d-%d %d:%d", &tmMulai.tm_mday, &tmMulai.tm_mon,
           &tmMulai.tm_year, &tmMulai.tm_hour, &tmMulai.tm_min);
    tmMulai.tm_mon -= 1;
    tmMulai.tm_year -= 1900;
    tmMulai.tm_isdst = -1;

    tmMulai.tm_mday += durasiHari;
    mktime(&tmMulai);
    strftime(estimasi, LEN_WAKTU, "%d-%m-%Y %H:%M", &tmMulai);
}

/* 30. hitungEstimasiJamOperasional  */
void hitungEstimasiJamOperasional(const char waktuMulai[], int durasiJam,
                                  char estimasi[])
{
    struct tm tmMulai = {0};
    int sisaHariIni = 0;
    int sisaDurasi = 0;

    /*  pecah waktu mulai, hitung sisa menit hari ini dan durasi */
    sscanf(waktuMulai, "%d-%d-%d %d:%d", &tmMulai.tm_mday, &tmMulai.tm_mon,
           &tmMulai.tm_year, &tmMulai.tm_hour, &tmMulai.tm_min);
    tmMulai.tm_mon -= 1;
    tmMulai.tm_year -= 1900;
    tmMulai.tm_isdst = -1;

    sisaHariIni = JAM_TUTUP * 60 - (tmMulai.tm_hour * 60 + tmMulai.tm_min);
    sisaDurasi = durasiJam * 60;

    /*  lompati jam di luar operasional */
    while (sisaDurasi > sisaHariIni) {
        sisaDurasi -= sisaHariIni;
        tmMulai.tm_mday += 1;
        tmMulai.tm_hour = JAM_BUKA;
        tmMulai.tm_min = 0;
        sisaHariIni = (JAM_TUTUP - JAM_BUKA) * 60;   /* 840 menit */
    }

    /*  tambahin sisa menit */
    tmMulai.tm_min += sisaDurasi;
    mktime(&tmMulai);
    strftime(estimasi, LEN_WAKTU, "%d-%m-%Y %H:%M", &tmMulai);
}

/*  31. buatID  */
void buatID(const Transaksi data[], int n, char id[])
{
    int terbesar = 0;
    int angka = 0;
    int i = 0;

    for (i = 0; i < n; i++) {
        angka = atoi(data[i].ID + 1);            /* lewati huruf 'L' */
        if (angka > terbesar) {
            terbesar = angka;
        }
    }
    /* LEN_ID = 8 muat "L" + maksimal 6 digit + '\0' */
    snprintf(id, LEN_ID, "L%03u", (unsigned int)(terbesar + 1) % 1000000u);
}

/* 32. tambahKeArray  */
void tambahKeArray(Transaksi **data, int *n, int *kapData, Transaksi baru)
{
    Transaksi *sementara = NULL;
    int kapasitasBaru = 0;

    /* perbesar array kalo penuh */
    if (*n >= *kapData) {
        kapasitasBaru = (*kapData > 0) ? *kapData * 2 : KAPASITAS_AWAL;
        sementara = realloc(*data, (size_t)kapasitasBaru * sizeof(Transaksi));
        if (sementara == NULL) {
            printf("Memori tidak cukup untuk menambah transaksi.\n");
            exit(1);
        }
        *data = sementara;
        *kapData = kapasitasBaru;
    }

    /* salin dan tambah jumlah */
    (*data)[*n] = baru;
    (*n)++;
}
/* Pemilik : rizky
 * Modul   : 1-5,41-55
 * Acuan   : laundry.h 
 */

/* show.c - Anggota 3: Menu 3 Show Data */
#include <ctype.h>
#include "laundry.h"

#define LEBAR_TABEL 152       /* lebar garis tabel transaksi */
#define LEBAR_GROUP 107       /* lebar garis tabel Group By */
#define LEBAR_REKAP 50        /* lebar garis rekapitulasi */

/* fungsi bantu: mencetak garis pemisah */
static void cetakGaris(int panjang) {
    int i=0;

    for(i=0; i<panjang; i++) {
        printf("-");
    }
    printf("\n");
}

/* fungsi bantu: membandingkan dua string tanpa membedakan huruf besar/kecil */
static int bandingTanpaKapital(const char a[], const char b[]) {
    int i=0;

    while(a[i]!='\0' && b[i]!='\0') {
        if(tolower((unsigned char)a[i])!=tolower((unsigned char)b[i])) {
            return tolower((unsigned char)a[i])-tolower((unsigned char)b[i]);
        }
        i++;
    }
    return tolower((unsigned char)a[i])-tolower((unsigned char)b[i]);
}

/* fungsi bantu: memeriksa format tanggal DD-MM-YYYY */
static bool formatTanggalValid(const char tanggal[]) {
    int i=0;

    if(strlen(tanggal)!=10) {
        return false;
    }
    for(i=0; i<10; i++) {
        if(i==2 || i==5) {
            if(tanggal[i]!='-') {
                return false;
            }
        } else if(tanggal[i]<'0' || tanggal[i]>'9') {
            return false;
        }
    }
    return true;
}

/* fungsi bantu: menahan layar supaya hasil sempat terbaca */
static void tungguEnter(void) {
    char bufEnter[LEN_INPUT]="";

    printf("\nTekan Enter untuk kembali ke submenu...");
    if(fgets(bufEnter, LEN_INPUT, stdin)!=NULL) {
        //buang sisa baris bila masukan lebih panjang dari buffer
        while(strchr(bufEnter, '\n')==NULL && fgets(bufEnter, LEN_INPUT, stdin)!=NULL) {
        }
    }
}

/* 41. showData */
void showData(const Transaksi data[], int n, const Membership member[], int m) {
    int pilihan=0;
    bool selesai=false;
    DataRekap rekap={0};
    GroupBy *grup=NULL;
    int jumlahGrup=0;

    while(!selesai) {
        bersihkanLayar();
        printf("SHOW DATA\n\n");
        printf("1. Tampilkan Keseluruhan Data\n");
        printf("2. Tampilkan Berdasarkan Kondisi\n");
        printf("3. Tampilkan Rekapitulasi\n");
        printf("4. Tampilkan Group By\n");
        printf("5. Kembali ke Menu Utama\n\n");
        pilihan=bacaInputAngka("Pilih Submenu: ");
        printf("\n");

        if(pilihan==1) {
            tampilkanSeluruhData(data, n);
            tungguEnter();
        } else if(pilihan==2) {
            tampilkanBerdasarkanKondisi(data, n);
            tungguEnter();
        } else if(pilihan==3) {
            hitungRekap(data, n, member, m, &rekap);
            tampilkanRekap(rekap);
            tungguEnter();
        } else if(pilihan==4) {
            kelompokkanPerNomor(data, n, member, m, &grup, &jumlahGrup);
            tampilkanPerNomor(grup, jumlahGrup);
            free(grup);
            grup=NULL;
            jumlahGrup=0;
            tungguEnter();
        } else if(pilihan==5) {
            selesai=true;
        } else {
            //masukan habis (EOF) tidak bisa dipilih ulang, kembali ke menu utama
            if(feof(stdin)) {
                selesai=true;
            } else {
                printf("Pilihan tidak valid, masukkan angka 1 sampai 5.\n");
                tungguEnter();
            }
        }
    }
}

/* 42. headerTabel */
void headerTabel(void) {
    cetakGaris(LEBAR_TABEL);
    printf("%-5s %-24s %-13s %-13s %-15s %6s %6s %10s %-11s %-16s %-16s %-6s\n",
           "ID", "Nama", "No Telepon", "Paket", "Jenis", "Berat", "Diskon",
           "Biaya", "Bayar", "Waktu Masuk", "Estimasi", "Member");
    cetakGaris(LEBAR_TABEL);
}

/* 43. tampilkanBarisTransaksi */
void tampilkanBarisTransaksi(Transaksi t) {
    printf("%-5s %-24s %-13s %-13s %-15s %3d kg %5d%% %10lld %-11s %-16s %-16s %-6s\n",
           t.ID, t.nama, t.noTelepon, t.paket, t.jenis, t.berat,
           t.persenDiskon, t.biaya, t.statusBayar, t.waktuMasuk, t.estimasi,
           t.statusMembership);
}

/* 44. tampilkanSeluruhData */
void tampilkanSeluruhData(const Transaksi data[], int n) {
    int i=0;

    printf("Data Seluruh Transaksi\n");
    headerTabel();

    if(n==0) {
        printf("Belum ada data\n");
    } else {
        for(i=0; i<n; i++) {
            tampilkanBarisTransaksi(data[i]);
        }
        cetakGaris(LEBAR_TABEL);
        printf("Jumlah transaksi: %d\n", n);
    }
}

/* 45. cocokkanKondisi */
bool cocokkanKondisi(Transaksi t, int kondisi, const char nilai[]) {
    const char *field=NULL;
    char tanggal[LEN_TANGGAL]="";

    if(kondisi==1) {
        field=t.paket;
    } else if(kondisi==2) {
        field=t.jenis;
    } else if(kondisi==3) {
        field=t.statusMembership;
    } else if(kondisi==4) {
        field=t.statusBayar;
    } else if(kondisi==5) {
        //tanggal diambil dari 10 karakter pertama waktuMasuk
        strncpy(tanggal, t.waktuMasuk, 10);
        tanggal[10]='\0';
        field=tanggal;
    } else {
        return false;
    }

    return bandingTanpaKapital(field, nilai)==0;
}

/* 46. tampilkanBerdasarkanKondisi */
void tampilkanBerdasarkanKondisi(const Transaksi data[], int n) {
    int kondisi=0;
    int kode=0;
    char nilai[LEN_INPUT]="";
    int jumlahCocok=0;
    int i=0;

    printf("Kondisi: 1. Paket Layanan 2. Jenis Layanan 3. Status Membership 4. Status Pembayaran 5. Waktu (Tanggal)\n");

    //pilih kondisi, ulangi sampai valid
    while(kondisi==0) {
        kondisi=bacaInputAngka("Pilih Kondisi: ");
        if(!validasiPilihan(kondisi, 5)) {
            if(feof(stdin)) {
                return;
            }
            printf("Kondisi tidak valid, pilih 1 sampai 5.\n");
            kondisi=0;
        }
    }

    //pilih atau ketik nilai yang dicari
    if(kondisi==1) {
        printf("Paket: 1. %s 2. %s 3. %s\n", NAMA_PAKET[0], NAMA_PAKET[1], NAMA_PAKET[2]);
        while(kode==0) {
            kode=bacaInputAngka("Pilih Paket: ");
            if(!validasiPilihan(kode, 3)) {
                if(feof(stdin)) {
                    return;
                }
                printf("Pilihan tidak valid, pilih 1 sampai 3.\n");
                kode=0;
            }
        }
        snprintf(nilai, LEN_INPUT, "%s", NAMA_PAKET[kode-1]);
    } else if(kondisi==2) {
        printf("Jenis: 1. %s 2. %s\n", NAMA_JENIS[0], NAMA_JENIS[1]);
        while(kode==0) {
            kode=bacaInputAngka("Pilih Jenis: ");
            if(!validasiPilihan(kode, 2)) {
                if(feof(stdin)) {
                    return;
                }
                printf("Pilihan tidak valid, pilih 1 sampai 2.\n");
                kode=0;
            }
        }
        snprintf(nilai, LEN_INPUT, "%s", NAMA_JENIS[kode-1]);
    } else if(kondisi==3) {
        printf("Status Membership: 1. %s 2. %s\n", STR_NONE, STR_MEMBER);
        while(kode==0) {
            kode=bacaInputAngka("Pilih Status: ");
            if(!validasiPilihan(kode, 2)) {
                if(feof(stdin)) {
                    return;
                }
                printf("Pilihan tidak valid, pilih 1 sampai 2.\n");
                kode=0;
            }
        }
        if(kode==1) {
            snprintf(nilai, LEN_INPUT, "%s", STR_NONE);
        } else {
            snprintf(nilai, LEN_INPUT, "%s", STR_MEMBER);
        }
    } else if(kondisi==4) {
        printf("Status Pembayaran: 1. %s 2. %s\n", STR_LUNAS, STR_BELUM_LUNAS);
        while(kode==0) {
            kode=bacaInputAngka("Pilih Status: ");
            if(!validasiPilihan(kode, 2)) {
                if(feof(stdin)) {
                    return;
                }
                printf("Pilihan tidak valid, pilih 1 sampai 2.\n");
                kode=0;
            }
        }
        if(kode==1) {
            snprintf(nilai, LEN_INPUT, "%s", STR_LUNAS);
        } else {
            snprintf(nilai, LEN_INPUT, "%s", STR_BELUM_LUNAS);
        }
    } else {
        //kondisi 5: tanggal diketik, ulangi sampai formatnya benar
        while(!formatTanggalValid(nilai)) {
            printf("Tanggal (DD-MM-YYYY): ");
            if(fgets(nilai, LEN_INPUT, stdin)==NULL) {
                return;
            }
            nilai[strcspn(nilai, "\r\n")]='\0';
            if(!formatTanggalValid(nilai)) {
                printf("Format tanggal harus DD-MM-YYYY.\n");
            }
        }
    }

    printf("\n");
    headerTabel();
    for(i=0; i<n; i++) {
        if(cocokkanKondisi(data[i], kondisi, nilai)) {
            tampilkanBarisTransaksi(data[i]);
            jumlahCocok=jumlahCocok+1;
        }
    }

    if(jumlahCocok==0) {
        printf("Tidak ada data yang sesuai\n");
    } else {
        cetakGaris(LEBAR_TABEL);
        printf("Jumlah data: %d\n", jumlahCocok);
    }
}

/* 47. hitungTotalBerat */
int hitungTotalBerat(const Transaksi data[], int n) {
    int total=0;
    int i=0;

    for(i=0; i<n; i++) {
        total=total+data[i].berat;
    }
    return total;
}

/* 48. hitungTransaksiDiskon */
int hitungTransaksiDiskon(const Transaksi data[], int n) {
    int jumlah=0;
    int i=0;

    for(i=0; i<n; i++) {
        //transaksi gratis (diskon 100) ikut dihitung
        if(data[i].persenDiskon>0) {
            jumlah=jumlah+1;
        }
    }
    return jumlah;
}

/* 49. hitungPendapatanMembership */
long long hitungPendapatanMembership(const Membership member[], int m) {
    long long total=0;
    int i=0;

    for(i=0; i<m; i++) {
        total=total+member[i].biaya;
    }
    return total;
}

/* 50. hitungPendapatanLaundry */
long long hitungPendapatanLaundry(const Transaksi data[], int n, const char statusBayar[]) {
    long long total=0;
    int i=0;

    for(i=0; i<n; i++) {
        //statusBayar kosong berarti semua transaksi dihitung
        if(statusBayar[0]=='\0' || strcmp(data[i].statusBayar, statusBayar)==0) {
            total=total+data[i].biaya;
        }
    }
    return total;
}

/* 51. hitungRekap */
void hitungRekap(const Transaksi data[], int n, const Membership member[], int m, DataRekap *rekap) {
    rekap->jumlahTransaksi=n;
    rekap->totalBerat=hitungTotalBerat(data, n);
    rekap->transaksiDiskon=hitungTransaksiDiskon(data, n);
    rekap->pendapatanMembership=hitungPendapatanMembership(member, m);
    rekap->totalPendapatan=hitungPendapatanLaundry(data, n, "")+rekap->pendapatanMembership;
    rekap->pendapatanDiterima=hitungPendapatanLaundry(data, n, STR_LUNAS)+rekap->pendapatanMembership;
    rekap->pendapatanBelumLunas=hitungPendapatanLaundry(data, n, STR_BELUM_LUNAS);
}

/* 52. tampilkanRekap */
void tampilkanRekap(DataRekap rekap) {
    printf("Rekapitulasi Data\n");
    cetakGaris(LEBAR_REKAP);
    printf("%-25s : %d\n", "Jumlah Transaksi", rekap.jumlahTransaksi);
    printf("%-25s : %d kg\n", "Total Berat", rekap.totalBerat);
    printf("%-25s : %d\n", "Transaksi Mendapat Diskon", rekap.transaksiDiskon);
    printf("%-25s : Rp%lld\n", "Pendapatan Membership", rekap.pendapatanMembership);
    printf("%-25s : Rp%lld\n", "Total Pendapatan", rekap.totalPendapatan);
    printf("%-25s : Rp%lld\n", "Pendapatan yang Diterima", rekap.pendapatanDiterima);
    printf("%-25s : Rp%lld\n", "Pendapatan Belum Lunas", rekap.pendapatanBelumLunas);
    cetakGaris(LEBAR_REKAP);
}

/* 53. kelompokkanPerNomor */
void kelompokkanPerNomor(const Transaksi data[], int n, const Membership member[], int m,
                         GroupBy **grup, int *jumlahGrup) {
    int i=0, j=0;
    int indeksGrup=-1;
    char waktu[LEN_WAKTU]="";
    char hariIni[LEN_TANGGAL]="";

    *jumlahGrup=0;
    //alokasi sebesar n elemen (minimal 1 supaya malloc tidak mengembalikan NULL)
    *grup=malloc(sizeof(GroupBy)*(n>0 ? n : 1));
    if(*grup==NULL) {
        printf("Memori tidak cukup.\n");
        return;
    }

    for(i=0; i<n; i++) {
        //cari grup dengan nomor telepon yang sama
        indeksGrup=-1;
        for(j=0; j<*jumlahGrup && indeksGrup==-1; j++) {
            if(strcmp((*grup)[j].noTelepon, data[i].noTelepon)==0) {
                indeksGrup=j;
            }
        }

        //belum ada, buat grup baru (nama dari transaksi terawal)
        if(indeksGrup==-1) {
            indeksGrup=*jumlahGrup;
            snprintf((*grup)[indeksGrup].noTelepon, LEN_TELP, "%s", data[i].noTelepon);
            snprintf((*grup)[indeksGrup].nama, LEN_NAMA, "%s", data[i].nama);
            (*grup)[indeksGrup].jumlahTransaksi=0;
            (*grup)[indeksGrup].totalBerat=0;
            (*grup)[indeksGrup].totalBiaya=0;
            (*grup)[indeksGrup].totalBelumLunas=0;
            (*grup)[indeksGrup].statusMember[0]='\0';
            *jumlahGrup=*jumlahGrup+1;
        }

        (*grup)[indeksGrup].jumlahTransaksi=(*grup)[indeksGrup].jumlahTransaksi+1;
        (*grup)[indeksGrup].totalBerat=(*grup)[indeksGrup].totalBerat+data[i].berat;
        (*grup)[indeksGrup].totalBiaya=(*grup)[indeksGrup].totalBiaya+data[i].biaya;
        if(strcmp(data[i].statusBayar, STR_BELUM_LUNAS)==0) {
            (*grup)[indeksGrup].totalBelumLunas=(*grup)[indeksGrup].totalBelumLunas+data[i].biaya;
        }
    }

    //status member diambil pada tanggal hari ini
    ambilWaktu(waktu);
    strncpy(hariIni, waktu, 10);
    hariIni[10]='\0';
    for(i=0; i<*jumlahGrup; i++) {
        if(statusMembershipAktif(member, m, (*grup)[i].noTelepon, hariIni)) {
            snprintf((*grup)[i].statusMember, LEN_STATUS_GB, "%s", STR_AKTIF);
        } else {
            snprintf((*grup)[i].statusMember, LEN_STATUS_GB, "%s", STR_TIDAK_AKTIF);
        }
    }
}

/* 55. tampilkanPerNomor */
void tampilkanPerNomor(const GroupBy grup[], int jumlahGrup) {
    int i=0;

    printf("Group By Nomor Telepon\n");
    cetakGaris(LEBAR_GROUP);
    printf("%-13s %-24s %13s %11s %11s %17s %-12s\n",
           "No Telepon", "Nama", "Jml Transaksi", "Total Berat", "Total Biaya",
           "Total Belum Lunas", "Status Member");
    cetakGaris(LEBAR_GROUP);

    if(jumlahGrup==0) {
        printf("Belum ada data\n");
    } else {
        for(i=0; i<jumlahGrup; i++) {
            printf("%-13s %-24s %13d %8d kg %11lld %17lld %-12s\n",
                   grup[i].noTelepon, grup[i].nama, grup[i].jumlahTransaksi,
                   grup[i].totalBerat, grup[i].totalBiaya,
                   grup[i].totalBelumLunas, grup[i].statusMember);
        }
        cetakGaris(LEBAR_GROUP);
    }
}