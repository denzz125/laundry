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