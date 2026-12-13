/*
 * ======================================================================
 *  APLIKASI PENCATATAN LAUNDRY  (Bahasa C, tampilan terminal/console)
 * ======================================================================
 *  Seluruh modul berada dalam satu file ini. Struktur modul mengikuti
 *  structure chart dan flowchart:
 *
 *    main
 *     |- modulInisialisasi   : siapkan data.txt dan member.txt, muat ke array
 *     |- modulInputData      : input n transaksi, validasi, hitung, simpan
 *     |- modulUpdateData     : update by ID, update membership by telepon
 *     |- modulShowData       : seluruh data, filter, rekapitulasi, group by
 *     `- modulKeluar         : bebaskan memori dan keluar
 *
 *  File data:
 *    data.txt    -> satu transaksi per baris, pemisah '|'
 *    member.txt  -> satu pembayaran membership per baris, pemisah '|'
 *
 *  Kompilasi : gcc -Wall -Wextra -std=c99 -o laundry laundry.c
 *  Jalankan  : ./laundry        (Windows: laundry.exe)
 * ======================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <errno.h>
#include <limits.h>

/* ---------------------------- Konstanta ----------------------------- */
#define FILE_DATA       "data.txt"
#define FILE_MEMBER     "member.txt"
#define FILE_TMP        "laundry.tmp"
#define HEADER_DATA     "ID|Nama|NoTelepon|Paket|Jenis|Berat|TarifPerKg|PersenDiskon|Biaya|StatusBayar|WaktuMasuk|Estimasi|StatusMembership|MulaiMember|AkhirMember|AwalRantai"
#define HEADER_MEMBER   "NoTelepon|TanggalBayar|Biaya|MulaiMember|AkhirMember|AwalRantai"

#define LEBAR           54      /* lebar garis menu                      */
#define LEBAR_TABEL     107     /* lebar garis tabel                     */
#define MAX_NAMA        24
#define MAX_TELP        13
#define KUOTA_REGULAR   20      /* batas transaksi per hari untuk Regular */
#define AMBANG_PADAT    100     /* kg per hari, di atasnya Regular 4 hari */
#define JAM_BUKA        7
#define JAM_TUTUP       21
#define BIAYA_MEMBER    20000
#define HARI_MEMBER     30

/* ------------------------------ Tipe -------------------------------- */
typedef struct {
    int       idnum;                  /* bagian angka dari ID (L001 -> 1) */
    char      id[12];
    char      nama[MAX_NAMA + 1];
    char      telp[MAX_TELP + 1];     /* digit saja                       */
    int       paket;                  /* 0 Regular, 1 Express, 2 Kilat    */
    int       jenis;                  /* 0 Cuci Kering, 1 Lengkap         */
    int       berat;                  /* kg, bilangan bulat >= 1          */
    long long tarif;
    int       diskon;                 /* 0, 5, 10, 100                    */
    long long biaya;
    int       lunas;                  /* 0 Belum Lunas, 1 Lunas           */
    time_t    masuk;                  /* WaktuMasuk (tidak pernah diubah) */
    time_t    estimasi;
    int       member;                 /* snapshot status membership       */
    time_t    mulai, akhir, awal;     /* snapshot periode dan awal rantai */
} Transaksi;

typedef struct {
    char      telp[MAX_TELP + 1];
    time_t    bayar;
    long long biaya;
    time_t    mulai, akhir, awal;
} Member;

/* ---------------------------- Data global --------------------------- */
static Transaksi *gData = NULL;  static int gN = 0,    gCap = 0;
static Member    *gMem  = NULL;  static int gNMem = 0, gCapMem = 0;

static const char *NAMA_PAKET[3] = { "Regular", "Express", "Express Kilat" };
static const char *NAMA_JENIS[2] = { "Cuci Kering", "Layanan Lengkap" };
static const long long TARIF[3][2] = {
    {  7000,  9000 },   /* Regular       */
    { 12000, 15000 },   /* Express       */
    { 15000, 18000 }    /* Express Kilat */
};

static void modulKeluar(void);

/* ======================================================================
 *  UTILITAS TAMPILAN DAN INPUT
 * ====================================================================== */

static void bersihLayar(void)
{
#ifdef _WIN32
    (void)!system("cls");
#else
    (void)!system("clear");
#endif
}

static void garis(char c, int n)
{
    int i;
    for (i = 0; i < n; i++) putchar(c);
    putchar('\n');
}

static void judul(const char *t)
{
    int pad = (LEBAR - (int)strlen(t)) / 2;
    garis('=', LEBAR);
    printf("%*s%s\n", pad, "", t);
    garis('=', LEBAR);
}

/* Buffer berputar agar beberapa pemanggilan bisa dipakai dalam satu printf */
static char *bufPutar(void)
{
    static char b[8][40];
    static int k = 0;
    k = (k + 1) % 8;
    return b[k];
}

/* 53200 -> "53.200" */
static const char *rp(long long v)
{
    char tmp[32];
    char *out = bufPutar();
    int len, i, pos = 0;
    snprintf(tmp, sizeof tmp, "%lld", v < 0 ? -v : v);
    len = (int)strlen(tmp);
    if (v < 0) out[pos++] = '-';
    for (i = 0; i < len; i++) {
        out[pos++] = tmp[i];
        if (i < len - 1 && (len - i - 1) % 3 == 0) out[pos++] = '.';
    }
    out[pos] = '\0';
    return out;
}

/* Baca satu baris. Sisa input yang melebihi buffer dibuang. */
static void bacaBaris(const char *prompt, char *buf, size_t n)
{
    size_t len;
    if (prompt) { printf("%s", prompt); fflush(stdout); }
    if (!fgets(buf, (int)n, stdin)) {          /* EOF: keluar dengan rapi */
        printf("\n");
        modulKeluar();
        exit(0);
    }
    len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[--len] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { /* buang sisa */ }
    }
    if (len > 0 && buf[len - 1] == '\r') buf[--len] = '\0';
}

static void trim(char *s)
{
    char *p = s;
    size_t len;
    while (isspace((unsigned char)*p)) p++;
    if (p != s) memmove(s, p, strlen(p) + 1);
    len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) s[--len] = '\0';
}

/* Baca bilangan bulat; return 1 jika valid */
static int bacaAngka(const char *prompt, int *out)
{
    char b[64], *p, *e;
    long v;
    bacaBaris(prompt, b, sizeof b);
    p = b;
    while (isspace((unsigned char)*p)) p++;
    if (!*p) return 0;
    errno = 0;
    v = strtol(p, &e, 10);
    while (isspace((unsigned char)*e)) e++;
    if (*e || errno || v < INT_MIN || v > INT_MAX) return 0;
    *out = (int)v;
    return 1;
}

/* Ulangi sampai pengguna memilih angka dalam rentang [lo, hi] */
static int pilihAngka(const char *prompt, int lo, int hi)
{
    int v;
    for (;;) {
        if (bacaAngka(prompt, &v) && v >= lo && v <= hi) return v;
        printf("Pilihan tidak valid. Masukkan angka %d sampai %d.\n", lo, hi);
    }
}

static int bacaYN(const char *prompt)
{
    char b[32];
    for (;;) {
        bacaBaris(prompt, b, sizeof b);
        trim(b);
        if ((b[0] == 'Y' || b[0] == 'y') && b[1] == '\0') return 1;
        if ((b[0] == 'N' || b[0] == 'n') && b[1] == '\0') return 0;
        printf("Masukkan Y atau N.\n");
    }
}

static void tungguEnter(const char *pesan)
{
    char b[16];
    bacaBaris(pesan, b, sizeof b);
}

/* ======================================================================
 *  UTILITAS WAKTU (time.h)
 * ====================================================================== */

/* Bangun time_t dari komponen; (time_t)-1 jika tanggal tidak valid */
static time_t buatWaktu(int d, int m, int y, int h, int mi)
{
    struct tm t;
    time_t r;
    if (y < 1970 || y > 2200) return (time_t)-1;
    memset(&t, 0, sizeof t);
    t.tm_mday = d; t.tm_mon = m - 1; t.tm_year = y - 1900;
    t.tm_hour = h; t.tm_min = mi; t.tm_isdst = -1;
    r = mktime(&t);
    if (r == (time_t)-1) return r;
    if (t.tm_mday != d || t.tm_mon != m - 1 || t.tm_year != y - 1900 ||
        t.tm_hour != h || t.tm_min != mi) return (time_t)-1;
    return r;
}

/* "DD-MM-YYYY" -> time_t pukul 12:00 (tanggal saja) */
static int parseTanggal(const char *s, time_t *out)
{
    int d, m, y, n = 0;
    time_t r;
    if (sscanf(s, "%d-%d-%d%n", &d, &m, &y, &n) != 3 || s[n]) return 0;
    r = buatWaktu(d, m, y, 12, 0);
    if (r == (time_t)-1) return 0;
    *out = r;
    return 1;
}

/* "DD-MM-YYYY HH:MM" -> time_t */
static int parseWaktu(const char *s, time_t *out)
{
    int d, m, y, h, mi, n = 0;
    time_t r;
    if (sscanf(s, "%d-%d-%d %d:%d%n", &d, &m, &y, &h, &mi, &n) != 5 || s[n])
        return 0;
    r = buatWaktu(d, m, y, h, mi);
    if (r == (time_t)-1) return 0;
    *out = r;
    return 1;
}

static const char *fTgl(time_t t)
{
    char *b = bufPutar();
    struct tm *p = localtime(&t);
    strftime(b, 40, "%d-%m-%Y", p);
    return b;
}

static const char *fWaktu(time_t t)
{
    char *b = bufPutar();
    struct tm *p = localtime(&t);
    strftime(b, 40, "%d-%m-%Y %H:%M", p);
    return b;
}

/* Kunci perbandingan tanggal: YYYYMMDD */
static int kunciTgl(time_t t)
{
    struct tm *p = localtime(&t);
    return (p->tm_year + 1900) * 10000 + (p->tm_mon + 1) * 100 + p->tm_mday;
}

/* Jam sistem, detik dibuang (format penyimpanan hanya sampai menit) */
static time_t waktuSekarang(void)
{
    time_t t = time(NULL);
    struct tm c = *localtime(&t);
    c.tm_sec = 0; c.tm_isdst = -1;
    return mktime(&c);
}

/* Tanggal hari ini pukul 12:00 */
static time_t hariIni(void)
{
    time_t t = time(NULL);
    struct tm c = *localtime(&t);
    c.tm_hour = 12; c.tm_min = 0; c.tm_sec = 0; c.tm_isdst = -1;
    return mktime(&c);
}

static time_t tambahHari(time_t t, int n)
{
    struct tm c = *localtime(&t);
    c.tm_mday += n; c.tm_isdst = -1;
    return mktime(&c);
}

/* Waktu mulai hitung estimasi (aturan jam operasional 07.00 - 21.00) */
static time_t mulaiHitung(time_t masuk)
{
    struct tm c = *localtime(&masuk);
    if (c.tm_hour < JAM_BUKA) {
        c.tm_hour = JAM_BUKA; c.tm_min = 0;
    } else if (c.tm_hour >= JAM_TUTUP) {
        c.tm_mday++; c.tm_hour = JAM_BUKA; c.tm_min = 0;
    }
    c.tm_sec = 0; c.tm_isdst = -1;
    return mktime(&c);
}

/* Tambah 'jam' jam operasional; hanya 07.00-21.00 yang dihitung */
static time_t tambahJamOperasional(time_t start, int jam)
{
    int sisa = jam * 60;
    struct tm c = *localtime(&start);
    for (;;) {
        int tersedia = JAM_TUTUP * 60 - (c.tm_hour * 60 + c.tm_min);
        if (sisa <= tersedia) {
            c.tm_min += sisa; c.tm_isdst = -1;
            return mktime(&c);
        }
        sisa -= tersedia;
        c.tm_mday++; c.tm_hour = JAM_BUKA; c.tm_min = 0; c.tm_sec = 0;
        c.tm_isdst = -1;
        mktime(&c);                       /* normalisasi tanggal */
    }
}

static time_t hitungEstimasi(time_t masuk, int paket, int padat)
{
    time_t mulai = mulaiHitung(masuk);
    if (paket == 0) return tambahHari(mulai, padat ? 4 : 3);
    return tambahJamOperasional(mulai, paket == 1 ? 24 : 8);
}

/* ======================================================================
 *  VALIDASI INPUT
 * ====================================================================== */

/* Ambil digit saja; valid jika 1..13 digit */
static int normTelp(const char *in, char *out)
{
    int n = 0;
    for (; *in; in++)
        if (isdigit((unsigned char)*in)) {
            if (n >= MAX_TELP) return 0;
            out[n++] = *in;
        }
    out[n] = '\0';
    return n >= 1;
}

/* Nama: tidak kosong, maks 24 karakter; '|' diganti '/' */
static int validasiNama(char *s)
{
    char *p;
    trim(s);
    if (!s[0] || strlen(s) > MAX_NAMA) return 0;
    for (p = s; *p; p++) if (*p == '|') *p = '/';
    return 1;
}

static void inputNama(const char *prompt, char *out)
{
    char b[256];
    for (;;) {
        bacaBaris(prompt, b, sizeof b);
        if (validasiNama(b)) { strcpy(out, b); return; }
        printf("Nama tidak boleh kosong dan maksimal %d karakter.\n", MAX_NAMA);
    }
}

static void inputTelp(const char *prompt, char *out)
{
    char b[128];
    for (;;) {
        bacaBaris(prompt, b, sizeof b);
        if (normTelp(b, out)) return;
        printf("Nomor telepon harus berisi 1 sampai %d digit.\n", MAX_TELP);
    }
}

static int inputBerat(const char *prompt)
{
    int v;
    for (;;) {
        if (bacaAngka(prompt, &v) && v >= 1) return v;
        printf("Berat harus bilangan bulat minimal 1.\n");
    }
}

static int inputJenis(void)
{
    printf("\nPilih Jenis Layanan:\n1. Cuci Kering\n2. Layanan Lengkap\n");
    return pilihAngka("Pilih Jenis Layanan: ", 1, 2) - 1;
}

/* ======================================================================
 *  PENYIMPANAN FILE
 * ====================================================================== */

static void tulisBaris(FILE *f, const Transaksi *t)
{
    fprintf(f, "%s|%s|%s|%s|%s|%d|%lld|%d|%lld|%s|%s|%s|%s|%s|%s|%s\n",
            t->id, t->nama, t->telp, NAMA_PAKET[t->paket], NAMA_JENIS[t->jenis],
            t->berat, t->tarif, t->diskon, t->biaya,
            t->lunas ? "Lunas" : "Belum Lunas",
            fWaktu(t->masuk), fWaktu(t->estimasi),
            t->member ? "Member" : "None",
            t->member ? fTgl(t->mulai) : "",
            t->member ? fTgl(t->akhir) : "",
            t->member ? fTgl(t->awal)  : "");
}

static void tulisBarisMember(FILE *f, const Member *m)
{
    fprintf(f, "%s|%s|%lld|%s|%s|%s\n", m->telp, fTgl(m->bayar), m->biaya,
            fTgl(m->mulai), fTgl(m->akhir), fTgl(m->awal));
}

/* Ganti file utama dengan file sementara */
static int gantiFile(const char *tmp, const char *tujuan)
{
    if (rename(tmp, tujuan) == 0) return 1;
    remove(tujuan);                     /* Windows: rename gagal jika tujuan ada */
    return rename(tmp, tujuan) == 0;
}

/* Simpan ulang seluruh data.txt lewat file sementara */
static int simpanSemua(void)
{
    int i, ok;
    FILE *f = fopen(FILE_TMP, "w");
    if (!f) return 0;
    fprintf(f, "%s\n", HEADER_DATA);
    for (i = 0; i < gN; i++) tulisBaris(f, &gData[i]);
    ok = !ferror(f);
    if (fclose(f) != 0) ok = 0;
    if (!ok) { remove(FILE_TMP); return 0; }
    return gantiFile(FILE_TMP, FILE_DATA);
}

static int appendTransaksi(const Transaksi *t)
{
    FILE *f = fopen(FILE_DATA, "a");
    if (!f) return 0;
    tulisBaris(f, t);
    if (fclose(f) != 0) return 0;
    return 1;
}

static int appendMember(const Member *m)
{
    FILE *f = fopen(FILE_MEMBER, "a");
    if (!f) return 0;
    tulisBarisMember(f, m);
    if (fclose(f) != 0) return 0;
    return 1;
}

/* ------------------------- Array dinamis ---------------------------- */

static int tambahKeArray(const Transaksi *t)
{
    if (gN == gCap) {
        int nc = gCap ? gCap * 2 : 16;
        Transaksi *p = realloc(gData, (size_t)nc * sizeof *p);
        if (!p) return 0;
        gData = p; gCap = nc;
    }
    gData[gN++] = *t;
    return 1;
}

static int tambahMemberKeArray(const Member *m)
{
    if (gNMem == gCapMem) {
        int nc = gCapMem ? gCapMem * 2 : 8;
        Member *p = realloc(gMem, (size_t)nc * sizeof *p);
        if (!p) return 0;
        gMem = p; gCapMem = nc;
    }
    gMem[gNMem++] = *m;
    return 1;
}

/* ------------------------- Pembacaan file --------------------------- */

static void buangCRLF(char *s)
{
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) s[--n] = '\0';
}

/* Pecah baris pada '|' (kolom kosong tetap dihitung) */
static int pecah(char *line, char *f[], int maks)
{
    int n = 0;
    char *p;
    f[n++] = line;
    for (p = line; *p && n < maks; p++)
        if (*p == '|') { *p = '\0'; f[n++] = p + 1; }
    return n;
}

static int cariIndeks(const char *const arr[], int n, const char *s)
{
    int i;
    for (i = 0; i < n; i++) if (strcmp(arr[i], s) == 0) return i;
    return -1;
}

static void muatData(void)
{
    FILE *f = fopen(FILE_DATA, "r");
    char line[1024];
    int first = 1;
    if (!f) return;
    while (fgets(line, sizeof line, f)) {
        char *fl[20];
        Transaksi t;
        if (first) { first = 0; continue; }          /* lewati header */
        buangCRLF(line);
        if (!line[0] || pecah(line, fl, 20) < 16) continue;
        memset(&t, 0, sizeof t);
        if (fl[0][0] != 'L') continue;
        t.idnum = atoi(fl[0] + 1);
        snprintf(t.id, sizeof t.id, "%s", fl[0]);
        snprintf(t.nama, sizeof t.nama, "%s", fl[1]);
        snprintf(t.telp, sizeof t.telp, "%s", fl[2]);
        t.paket = cariIndeks(NAMA_PAKET, 3, fl[3]);
        t.jenis = cariIndeks(NAMA_JENIS, 2, fl[4]);
        if (t.paket < 0 || t.jenis < 0) continue;
        t.berat  = atoi(fl[5]);
        t.tarif  = atoll(fl[6]);
        t.diskon = atoi(fl[7]);
        t.biaya  = atoll(fl[8]);
        t.lunas  = strcmp(fl[9], "Lunas") == 0;
        if (!parseWaktu(fl[10], &t.masuk) || !parseWaktu(fl[11], &t.estimasi))
            continue;
        t.member = strcmp(fl[12], "Member") == 0;
        if (t.member && (!parseTanggal(fl[13], &t.mulai) ||
                         !parseTanggal(fl[14], &t.akhir) ||
                         !parseTanggal(fl[15], &t.awal)))
            continue;
        if (!tambahKeArray(&t)) break;
    }
    fclose(f);
}

static void muatMember(void)
{
    FILE *f = fopen(FILE_MEMBER, "r");
    char line[512];
    int first = 1;
    if (!f) return;
    while (fgets(line, sizeof line, f)) {
        char *fl[10];
        Member m;
        if (first) { first = 0; continue; }
        buangCRLF(line);
        if (!line[0] || pecah(line, fl, 10) < 6) continue;
        memset(&m, 0, sizeof m);
        snprintf(m.telp, sizeof m.telp, "%s", fl[0]);
        m.biaya = atoll(fl[2]);
        if (!parseTanggal(fl[1], &m.bayar) || !parseTanggal(fl[3], &m.mulai) ||
            !parseTanggal(fl[4], &m.akhir) || !parseTanggal(fl[5], &m.awal))
            continue;
        if (!tambahMemberKeArray(&m)) break;
    }
    fclose(f);
}

/* Buat file beserta header jika belum ada */
static int pastikanFile(const char *nama, const char *header)
{
    FILE *f = fopen(nama, "r");
    if (f) { fclose(f); return 1; }
    f = fopen(nama, "w");
    if (!f) return 0;
    fprintf(f, "%s\n", header);
    return fclose(f) == 0;
}

/* ======================================================================
 *  MODUL INISIALISASI DATA
 * ====================================================================== */
static void modulInisialisasi(void)
{
    if (!pastikanFile(FILE_DATA, HEADER_DATA) ||
        !pastikanFile(FILE_MEMBER, HEADER_MEMBER)) {
        printf("Gagal membuat file data. Periksa izin tulis pada folder program.\n");
        exit(1);
    }
    muatData();
    muatMember();
}

/* ======================================================================
 *  LOGIKA BISNIS: kuota, kepadatan, membership, diskon
 * ====================================================================== */

/* Jumlah seluruh transaksi (semua paket) pada tanggal yang sama */
static int jumlahTransaksiHari(time_t masuk)
{
    int i, k = kunciTgl(masuk), c = 0;
    for (i = 0; i < gN; i++) if (kunciTgl(gData[i].masuk) == k) c++;
    return c;
}

/* Total berat pada tanggal yang sama, mengabaikan transaksi ber-idnum tertentu */
static long long beratTanggal(time_t masuk, int kecualiIdnum)
{
    int i, k = kunciTgl(masuk);
    long long s = 0;
    for (i = 0; i < gN; i++)
        if (kunciTgl(gData[i].masuk) == k && gData[i].idnum != kecualiIdnum)
            s += gData[i].berat;
    return s;
}

/* Baris membership yang aktif pada tanggal T (akhir terjauh jika lebih dari satu) */
static const Member *cariMemberAktif(const char *telp, int tglKey)
{
    const Member *hasil = NULL;
    int i;
    for (i = 0; i < gNMem; i++) {
        if (strcmp(gMem[i].telp, telp) != 0) continue;
        if (kunciTgl(gMem[i].mulai) <= tglKey && tglKey <= kunciTgl(gMem[i].akhir))
            if (!hasil || gMem[i].akhir > hasil->akhir) hasil = &gMem[i];
    }
    return hasil;
}

/* Baris membership dengan AkhirMember terjauh */
static const Member *cariMemberTerakhir(const char *telp)
{
    const Member *hasil = NULL;
    int i;
    for (i = 0; i < gNMem; i++)
        if (strcmp(gMem[i].telp, telp) == 0)
            if (!hasil || gMem[i].akhir > hasil->akhir) hasil = &gMem[i];
    return hasil;
}

/* Banyak transaksi dalam rantai member (telepon + AwalRantai sama), idnum <= batas */
static int nomorRantai(const char *telp, time_t awal, int batasIdnum)
{
    int i, c = 0, ka = kunciTgl(awal);
    for (i = 0; i < gN; i++)
        if (gData[i].member && strcmp(gData[i].telp, telp) == 0 &&
            kunciTgl(gData[i].awal) == ka && gData[i].idnum <= batasIdnum)
            c++;
    return c;
}

/* Aturan diskon berurutan (bagian 5.1 deskripsi produk) */
static int hitungDiskon(int member, int nomor, int berat)
{
    if (member) return (nomor % 5 == 0) ? 100 : 10;
    return (berat > 5) ? 5 : 0;
}

static long long hitungBiaya(int berat, long long tarif, int diskon)
{
    return (long long)berat * tarif * (100 - diskon) / 100;
}

static int idBerikut(char *idOut, size_t n)
{
    int i, mx = 0;
    for (i = 0; i < gN; i++) if (gData[i].idnum > mx) mx = gData[i].idnum;
    snprintf(idOut, n, "L%03d", mx + 1);
    return mx + 1;
}

/* Hitung ulang tarif, diskon, biaya, estimasi (dipakai saat update jenis/berat) */
static void hitungUlang(Transaksi *t)
{
    int nomor = t->member ? nomorRantai(t->telp, t->awal, t->idnum) : 0;
    int padat = beratTanggal(t->masuk, t->idnum) + t->berat > AMBANG_PADAT;
    t->tarif    = TARIF[t->paket][t->jenis];
    t->diskon   = hitungDiskon(t->member, nomor, t->berat);
    t->biaya    = hitungBiaya(t->berat, t->tarif, t->diskon);
    t->estimasi = hitungEstimasi(t->masuk, t->paket, padat);
}

static Transaksi *cariID(const char *id)
{
    int i;
    for (i = 0; i < gN; i++) if (strcmp(gData[i].id, id) == 0) return &gData[i];
    return NULL;
}

/* ======================================================================
 *  MODUL INPUT DATA
 * ====================================================================== */

static void inputSatuTransaksi(int ke)
{
    Transaksi t;
    const Member *m;
    int nomor = 0, padat;

    memset(&t, 0, sizeof t);
    printf("\n---------------- TRANSAKSI KE-%d ----------------\n", ke);
    inputNama("Masukkan Nama Pelanggan: ", t.nama);
    inputTelp("Masukkan Nomor Telepon: ", t.telp);

    printf("\nPilih Paket Layanan:\n1. Regular\n2. Express\n3. Express Kilat\n");
    t.paket = pilihAngka("Pilih Paket: ", 1, 3) - 1;

    /* WaktuMasuk diambil dari jam sistem (dipakai juga untuk cek kuota) */
    t.masuk = waktuSekarang();

    if (t.paket == 0 && jumlahTransaksiHari(t.masuk) >= KUOTA_REGULAR) {
        printf("\nKuota Regular hari ini telah mencapai %d transaksi.\n", KUOTA_REGULAR);
        printf("Transaksi Regular tidak dapat diterima.\n\n");
        if (!bacaYN("Apakah ingin mengganti paket? (Y/N): ")) {
            printf("Transaksi ini dilewati dan tidak disimpan.\n");
            return;
        }
        printf("Pilih Paket Pengganti:\n1. Express\n2. Express Kilat\n");
        t.paket = pilihAngka("Pilih Paket: ", 1, 2);   /* 1 -> Express, 2 -> Kilat */
    }

    t.jenis = inputJenis();
    printf("\n");
    t.berat = inputBerat("Masukkan Berat Cucian (kg): ");

    /* Snapshot membership pada tanggal WaktuMasuk */
    m = cariMemberAktif(t.telp, kunciTgl(t.masuk));
    if (m) {
        t.member = 1;
        t.mulai = m->mulai; t.akhir = m->akhir; t.awal = m->awal;
        nomor = nomorRantai(t.telp, t.awal, INT_MAX) + 1;   /* termasuk transaksi ini */
    }

    t.tarif  = TARIF[t.paket][t.jenis];
    t.diskon = hitungDiskon(t.member, nomor, t.berat);
    t.biaya  = hitungBiaya(t.berat, t.tarif, t.diskon);
    padat    = beratTanggal(t.masuk, -1) + t.berat > AMBANG_PADAT;
    t.estimasi = hitungEstimasi(t.masuk, t.paket, padat);
    t.lunas  = 0;
    t.idnum  = idBerikut(t.id, sizeof t.id);

    if (!appendTransaksi(&t) || !tambahKeArray(&t)) {
        printf("\nGagal menyimpan transaksi (file atau memori bermasalah).\n");
        return;
    }

    printf("\nWaktu Masuk        : %s\n", fWaktu(t.masuk));
    printf("Status Membership  : %s\n", t.member ? "Member" : "None");
    printf("Tarif per kg       : Rp%s\n", rp(t.tarif));
    printf("Diskon             : %d%%\n", t.diskon);
    if (t.diskon == 100)
        printf("Keterangan         : Transaksi ke-%d rantai member (gratis)\n", nomor);
    printf("Biaya              : Rp%s\n", rp(t.biaya));
    printf("Estimasi Selesai   : %s\n", fWaktu(t.estimasi));
    printf("Status Pembayaran  : Belum Lunas\n");
    printf("Data transaksi berhasil ditambahkan (ID: %s).\n", t.id);
}

static void modulInputData(void)
{
    int n, i;
    bersihLayar();
    judul("INPUT DATA");
    for (;;) {
        if (bacaAngka("Berapa transaksi yang ingin ditambahkan? ", &n) && n >= 1) break;
        printf("Jumlah transaksi harus bilangan bulat minimal 1.\n");
    }
    for (i = 1; i <= n; i++) inputSatuTransaksi(i);
    printf("\n");
    garis('=', LEBAR);
    tungguEnter("Tekan Enter untuk kembali...");
}

/* ======================================================================
 *  MODUL UPDATE DATA
 * ====================================================================== */

static void updateByID(void)
{
    char b[64], id[64];
    Transaksi *t;
    int f;

    bacaBaris("Masukkan ID Transaksi: ", b, sizeof b);
    trim(b);
    snprintf(id, sizeof id, "%s", b);
    { char *p; for (p = id; *p; p++) *p = (char)toupper((unsigned char)*p); }

    t = cariID(id);
    if (!t) { printf("ID transaksi tidak ditemukan.\n"); return; }

    printf("\nData Transaksi:\n");
    printf("ID                 : %s\n", t->id);
    printf("Nama               : %s\n", t->nama);
    printf("Nomor Telepon      : %s\n", t->telp);
    printf("Paket Layanan      : %s\n", NAMA_PAKET[t->paket]);
    printf("Jenis Layanan      : %s\n", NAMA_JENIS[t->jenis]);
    printf("Berat              : %d kg\n", t->berat);
    printf("Status Pembayaran  : %s\n", t->lunas ? "Lunas" : "Belum Lunas");

    printf("\nPilih data yang akan diubah:\n");
    printf("1. Nama\n2. Nomor Telepon\n3. Jenis Layanan\n4. Berat\n5. Status Pembayaran\n");
    if (!bacaAngka("Pilih Field: ", &f) || f < 1 || f > 5) {
        printf("Pilihan field tidak valid.\n");
        return;
    }

    switch (f) {
    case 1:
        printf("\n");
        inputNama("Masukkan Nama Baru: ", t->nama);
        break;
    case 2:
        printf("\n");
        inputTelp("Masukkan Nomor Telepon Baru: ", t->telp);
        break;
    case 3:
        t->jenis = inputJenis();
        hitungUlang(t);
        break;
    case 4:
        printf("\n");
        t->berat = inputBerat("Masukkan Berat Baru (kg): ");
        hitungUlang(t);
        break;
    case 5:
        printf("\nPilih Status Pembayaran:\n1. Lunas\n2. Belum Lunas\n");
        t->lunas = (pilihAngka("Pilih Status: ", 1, 2) == 1);
        break;
    }

    if (!simpanSemua()) {
        printf("Gagal menyimpan perubahan ke %s.\n", FILE_DATA);
        return;
    }
    switch (f) {
    case 1: printf("Nama berhasil diperbarui.\n"); break;
    case 2: printf("Nomor telepon berhasil diperbarui.\n"); break;
    case 3:
    case 4:
        printf("%s berhasil diperbarui.\n", f == 3 ? "Jenis layanan" : "Berat");
        printf("Tarif per kg       : Rp%s\n", rp(t->tarif));
        printf("Diskon             : %d%%\n", t->diskon);
        printf("Biaya              : Rp%s\n", rp(t->biaya));
        printf("Estimasi Selesai   : %s\n", fWaktu(t->estimasi));
        break;
    case 5: printf("Status pembayaran berhasil diperbarui.\n"); break;
    }
}

static void updateMembership(void)
{
    char b[128], telp[MAX_TELP + 1];
    int i, ada = 0, aktif;
    time_t hari;
    const Member *pa, *pt;
    Member terakhir, baru;
    int punyaTerakhir;

    bacaBaris("Masukkan Nomor Telepon: ", b, sizeof b);
    if (!normTelp(b, telp)) {
        printf("Nomor telepon tidak valid (harus 1 sampai %d digit).\n", MAX_TELP);
        return;
    }
    for (i = 0; i < gN; i++) if (strcmp(gData[i].telp, telp) == 0) { ada = 1; break; }
    if (!ada) {
        printf("Pelanggan tidak ditemukan.\n");
        printf("Membership tidak dapat diaktifkan karena nomor telepon belum memiliki transaksi.\n");
        return;
    }

    hari = hariIni();
    pa = cariMemberAktif(telp, kunciTgl(hari));
    aktif = (pa != NULL);
    pt = cariMemberTerakhir(telp);
    punyaTerakhir = (pt != NULL);
    if (pt) terakhir = *pt;               /* salin: pointer dapat berubah saat realloc */

    printf("\nData Membership Pelanggan\n");
    printf("Nomor Telepon       : %s\n", telp);
    printf("Status Membership   : %s\n", aktif ? "Member (Aktif)" : "Non Member");
    if (!punyaTerakhir)
        printf("Periode Membership  : Belum pernah aktif\n");
    else
        printf("Periode Membership  : %s s.d. %s%s\n", fTgl(terakhir.mulai),
               fTgl(terakhir.akhir), aktif ? "" : " (sudah berakhir)");
    printf("Biaya Membership    : Rp%s untuk %d hari\n\n", rp(BIAYA_MEMBER), HARI_MEMBER);

    if (!bacaYN(aktif ? "Apakah pelanggan ingin memperpanjang Membership? (Y/N): "
                      : "Apakah pelanggan ingin membayar/mengaktifkan Membership? (Y/N): "))
        return;

    memset(&baru, 0, sizeof baru);
    snprintf(baru.telp, sizeof baru.telp, "%s", telp);
    baru.bayar = hari;
    baru.biaya = BIAYA_MEMBER;
    if (aktif) {                            /* menyambung: sisa hari tidak hilang */
        baru.mulai = tambahHari(terakhir.akhir, 1);
        baru.awal  = terakhir.awal;
    } else {                                /* baru atau setelah jeda: rantai baru */
        baru.mulai = hari;
        baru.awal  = hari;
    }
    baru.akhir = tambahHari(baru.mulai, HARI_MEMBER - 1);

    if (!appendMember(&baru) || !tambahMemberKeArray(&baru)) {
        printf("Gagal menyimpan pembayaran membership.\n");
        return;
    }
    printf("Pembayaran Membership berhasil.\n");
    printf("Tanggal Bayar       : %s\n", fTgl(baru.bayar));
    printf("Mulai Membership    : %s\n", fTgl(baru.mulai));
    printf("Akhir Membership    : %s\n", fTgl(baru.akhir));
    printf("Awal Rantai Member  : %s\n", fTgl(baru.awal));
    if (aktif) printf("Sisa masa aktif sebelumnya tetap diperhitungkan.\n");
}

static void modulUpdateData(void)
{
    for (;;) {
        int p;
        bersihLayar();
        judul("UPDATE DATA");
        printf("1. Berdasarkan ID Transaksi\n");
        printf("2. Berdasarkan Nomor Telepon\n");
        printf("3. Kembali ke Menu Utama\n");
        if (!bacaAngka("Pilih Menu: ", &p) || p < 1 || p > 3) {
            printf("Pilihan menu tidak valid.\n");
            tungguEnter("Tekan Enter untuk kembali...");
            continue;
        }
        if (p == 3) return;
        printf("\n");
        if (p == 1) updateByID(); else updateMembership();
        printf("\n");
        garis('=', LEBAR);
        tungguEnter("Tekan Enter untuk kembali...");
    }
}

/* ======================================================================
 *  MODUL SHOW DATA
 * ====================================================================== */

static void tabelHeader(void)
{
    garis('=', LEBAR_TABEL);
    printf("%-4s %-24s %-13s %-13s %-15s %5s %8s %6s %11s\n", "ID", "NAMA",
           "NOMOR TELEPON", "PAKET", "JENIS LAYANAN", "BERAT", "TARIF/KG",
           "DISKON", "BIAYA");
    garis('=', LEBAR_TABEL);
}

/* Tampilkan transaksi terpilih (idx), dua blok seperti rancangan tampilan */
static void tampilTabel(const int *idx, int cnt)
{
    int i;
    char dsk[16];
    if (cnt == 0) { printf("Tidak ada data yang cocok.\n"); return; }

    tabelHeader();
    for (i = 0; i < cnt; i++) {
        const Transaksi *t = &gData[idx[i]];
        snprintf(dsk, sizeof dsk, "%d%%", t->diskon);
        printf("%-4s %-24s %-13s %-13s %-15s %5d %8s %6s %11s\n", t->id, t->nama,
               t->telp, NAMA_PAKET[t->paket], NAMA_JENIS[t->jenis], t->berat,
               rp(t->tarif), dsk, rp(t->biaya));
    }
    garis('-', LEBAR_TABEL);
    printf("%-4s %-13s %-16s %-16s %s\n", "ID", "STATUS BAYAR", "WAKTU MASUK",
           "ESTIMASI SELESAI", "STATUS MEMBERSHIP");
    garis('-', LEBAR_TABEL);
    for (i = 0; i < cnt; i++) {
        const Transaksi *t = &gData[idx[i]];
        printf("%-4s %-13s %-16s %-16s %s\n", t->id,
               t->lunas ? "Lunas" : "Belum Lunas", fWaktu(t->masuk),
               fWaktu(t->estimasi), t->member ? "Member" : "None");
    }
    garis('=', LEBAR_TABEL);
}

static void showSeluruh(void)
{
    int i, *idx;
    printf("\n");
    if (gN == 0) { printf("Belum ada data transaksi.\n"); return; }
    idx = malloc((size_t)gN * sizeof *idx);
    if (!idx) { printf("Memori tidak cukup.\n"); return; }
    for (i = 0; i < gN; i++) idx[i] = i;
    tampilTabel(idx, gN);
    free(idx);
}

static void showFilter(void)
{
    int f, v = 0, i, cnt = 0, *idx;
    time_t tgl = 0;
    char judulFilter[96], b[64];

    printf("\nPilih Filter:\n1. Paket Layanan\n2. Jenis Layanan\n");
    printf("3. Status Pembayaran\n4. Status Membership\n5. Waktu (Tanggal)\n");
    if (!bacaAngka("Pilih Filter: ", &f) || f < 1 || f > 5) {
        printf("Pilihan filter tidak valid.\n");
        return;
    }

    switch (f) {
    case 1:
        printf("\nPilih Paket Layanan:\n1. Regular\n2. Express\n3. Express Kilat\n");
        v = pilihAngka("Pilih Paket: ", 1, 3) - 1;
        snprintf(judulFilter, sizeof judulFilter, "Paket Layanan %s", NAMA_PAKET[v]);
        break;
    case 2:
        printf("\nPilih Jenis Layanan:\n1. Cuci Kering\n2. Layanan Lengkap\n");
        v = pilihAngka("Pilih Jenis Layanan: ", 1, 2) - 1;
        snprintf(judulFilter, sizeof judulFilter, "Jenis Layanan %s", NAMA_JENIS[v]);
        break;
    case 3:
        printf("\nPilih Status Pembayaran:\n1. Lunas\n2. Belum Lunas\n");
        v = (pilihAngka("Pilih Status: ", 1, 2) == 1);
        snprintf(judulFilter, sizeof judulFilter, "Status Pembayaran %s",
                 v ? "Lunas" : "Belum Lunas");
        break;
    case 4:
        printf("\nPilih Status Membership:\n1. Member\n2. None\n");
        v = (pilihAngka("Pilih Status: ", 1, 2) == 1);
        snprintf(judulFilter, sizeof judulFilter, "Status Membership %s",
                 v ? "Member" : "None");
        break;
    default:
        for (;;) {
            bacaBaris("\nMasukkan Tanggal (DD-MM-YYYY): ", b, sizeof b);
            trim(b);
            if (parseTanggal(b, &tgl)) break;
            printf("Format tanggal tidak valid. Contoh: 09-12-2026\n");
        }
        snprintf(judulFilter, sizeof judulFilter, "Tanggal %s", fTgl(tgl));
        break;
    }

    idx = malloc((size_t)(gN ? gN : 1) * sizeof *idx);
    if (!idx) { printf("Memori tidak cukup.\n"); return; }
    for (i = 0; i < gN; i++) {
        const Transaksi *t = &gData[i];
        int cocok = 0;
        switch (f) {
        case 1: cocok = (t->paket == v); break;
        case 2: cocok = (t->jenis == v); break;
        case 3: cocok = (t->lunas == v); break;
        case 4: cocok = (t->member == v); break;
        default: cocok = (kunciTgl(t->masuk) == kunciTgl(tgl)); break;
        }
        if (cocok) idx[cnt++] = i;
    }
    printf("\nData dengan %s:\n", judulFilter);
    tampilTabel(idx, cnt);
    free(idx);
}

static void showRekap(void)
{
    int i, diskonCount = 0;
    long long totalBerat = 0, totalLaundry = 0, lunasSum = 0, belumSum = 0, pendMember = 0;

    for (i = 0; i < gN; i++) {
        totalBerat   += gData[i].berat;
        totalLaundry += gData[i].biaya;
        if (gData[i].diskon > 0) diskonCount++;
        if (gData[i].lunas) lunasSum += gData[i].biaya; else belumSum += gData[i].biaya;
    }
    for (i = 0; i < gNMem; i++) pendMember += gMem[i].biaya;

    printf("\n===================== REKAPITULASI =====================\n");
    printf("Jumlah Transaksi              : %d\n", gN);
    printf("Total Berat                   : %lld kg\n", totalBerat);
    printf("Transaksi Mendapat Diskon     : %d\n", diskonCount);
    printf("Pendapatan Membership         : Rp%s\n", rp(pendMember));
    printf("Total Pendapatan              : Rp%s\n", rp(totalLaundry + pendMember));
    printf("Pendapatan yang Diterima      : Rp%s\n", rp(lunasSum + pendMember));
    printf("Pendapatan Belum Lunas        : Rp%s\n", rp(belumSum));
    printf("========================================================\n");
}

static void showGroupBy(void)
{
    int i, j, hk = kunciTgl(hariIni());

    printf("\n======================== GROUP BY ========================\n");
    printf("Data dikelompokkan berdasarkan Nomor Telepon.\n\n");
    if (gN == 0) { printf("Belum ada data transaksi.\n"); return; }

    printf("%-13s %-24s %9s %12s %12s %12s %-11s\n", "NOMOR TELEPON",
           "NAMA TERAWAL", "TRANSAKSI", "TOTAL BERAT", "TOTAL BIAYA",
           "BELUM LUNAS", "STATUS MEMBER");
    garis('-', 104);
    for (i = 0; i < gN; i++) {
        int pertama = 1, jml = 0, idAwal = INT_MAX;
        long long berat = 0, biaya = 0, belum = 0;
        const char *nama = "";
        for (j = 0; j < i; j++)
            if (strcmp(gData[j].telp, gData[i].telp) == 0) { pertama = 0; break; }
        if (!pertama) continue;
        for (j = 0; j < gN; j++) {
            if (strcmp(gData[j].telp, gData[i].telp) != 0) continue;
            jml++;
            berat += gData[j].berat;
            biaya += gData[j].biaya;
            if (!gData[j].lunas) belum += gData[j].biaya;
            if (gData[j].idnum < idAwal) { idAwal = gData[j].idnum; nama = gData[j].nama; }
        }
        {
            char kg[24];
            snprintf(kg, sizeof kg, "%lld kg", berat);
            printf("%-13s %-24s %9d %12s %12s %12s %-11s\n", gData[i].telp, nama,
                   jml, kg, rp(biaya), rp(belum),
                   cariMemberAktif(gData[i].telp, hk) ? "Aktif" : "Tidak Aktif");
        }
    }
    printf("========================================================\n");
}

static void modulShowData(void)
{
    for (;;) {
        int p;
        bersihLayar();
        judul("SHOW DATA");
        printf("1. Tampilkan Keseluruhan Data\n");
        printf("2. Tampilkan Berdasarkan Kondisi\n");
        printf("3. Tampilkan Rekapitulasi\n");
        printf("4. Tampilkan Group By\n");
        printf("5. Kembali ke Menu Utama\n");
        if (!bacaAngka("Pilih Menu: ", &p) || p < 1 || p > 5) {
            printf("Pilihan menu tidak valid.\n");
            tungguEnter("Tekan Enter untuk kembali...");
            continue;
        }
        if (p == 5) return;
        switch (p) {
        case 1: showSeluruh();  break;
        case 2: showFilter();   break;
        case 3: showRekap();    break;
        case 4: showGroupBy();  break;
        }
        tungguEnter("Tekan Enter untuk kembali...");
    }
}

/* ======================================================================
 *  MODUL KELUAR PROGRAM
 * ====================================================================== */
static void modulKeluar(void)
{
    printf("\nMembersihkan memori dan menutup program...\n");
    free(gData); gData = NULL; gN = gCap = 0;
    free(gMem);  gMem  = NULL; gNMem = gCapMem = 0;
    printf("Program selesai. Terima kasih.\n");
    garis('=', LEBAR);
}

/* ======================================================================
 *  PROGRAM UTAMA
 * ====================================================================== */
int main(void)
{
    modulInisialisasi();
    for (;;) {
        int p;
        bersihLayar();
        judul("MENU UTAMA");
        printf("1. Input Data\n2. Update Data\n3. Show Data\n4. Keluar Program\n");
        if (!bacaAngka("Pilih Menu: ", &p) || p < 1 || p > 4) {
            printf("Pilihan menu tidak valid.\n");
            tungguEnter("Tekan Enter untuk kembali...");
            continue;
        }
        switch (p) {
        case 1: modulInputData();  break;
        case 2: modulUpdateData(); break;
        case 3: modulShowData();   break;
        case 4: modulKeluar();     return 0;
        }
    }
}