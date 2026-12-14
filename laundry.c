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