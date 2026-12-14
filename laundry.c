/* input.c - Fitur Input Transaksi & Perhitungan (Menu 1)
 * Pemilik : Anggota 1
 * Modul   : 7, 13-20, 22, 24-32 (nomor sesuai Daftar Modul di laporan)
 * Acuan   : laundry.h (header bersama) dan bagian Algoritma di laporan.
 */
#include "laundry.h"

/* ------------------------------------------------------------------
 * Fungsi bantu khusus file ini (static, tidak terlihat dari file lain).
 * Membaca satu baris teks dari keyboard, membuang '\n', dan membuang
 * sisa masukan bila baris lebih panjang dari buffer.
 * ------------------------------------------------------------------ */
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
            /* buang sisa masukan */
        }
    }
}

/* ===== 7. tambahDataFile ===== */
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

/* ===== 13. validNama ===== */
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

/* ===== 14. validTelepon ===== */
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

/* ===== 15. validPilihan ===== */
bool validPilihan(int pilihan, int maks)
{
    return pilihan >= 1 && pilihan <= maks;
}

/* ===== 16. validBerat ===== */
bool validBerat(int berat)
{
    return berat >= 1;
}

/* ===== 17. inputData ===== */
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

    /* 1. jumlah transaksi minimal 1 */
    jumlah = bacaAngka("Jumlah transaksi: ");
    while (jumlah < 1) {
        printf("Jumlah transaksi harus berupa angka minimal 1.\n");
        jumlah = bacaAngka("Jumlah transaksi: ");
    }

    /* 2. proses tiap transaksi */
    for (i = 1; i <= jumlah; i++) {
        memset(&baru, 0, sizeof(baru));
        printf("\n--- Transaksi ke-%d ---\n", i);

        /* a. data pelanggan yang sudah valid */
        inputDataPelanggan(baru.nama, baru.noTelepon, &kodePaket, &kodeJenis,
                           &baru.berat);
        strcpy(baru.paket, NAMA_PAKET[kodePaket - 1]);
        strcpy(baru.jenis, NAMA_JENIS[kodeJenis - 1]);

        /* b. waktu masuk dan tanggalnya */
        ambilWaktuSekarang(baru.waktuMasuk);
        strncpy(tanggal, baru.waktuMasuk, 10);
        tanggal[10] = '\0';

        /* c. kuota harian Regular */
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

        /* d. snapshot membership pada tanggal WaktuMasuk */
        tentukanMembership(member, m, baru.noTelepon, tanggal,
                           baru.statusMembership, baru.mulaiMember,
                           baru.akhirMember, baru.awalRantai);

        /* e. tarif dan biaya awal */
        baru.tarifPerKg = getTarif(baru.paket, baru.jenis);
        biayaAwal = hitungBiayaAwal(baru.berat, baru.tarifPerKg);

        /* f. nomor rantai, diskon, biaya akhir */
        nomorRantai = 0;
        if (strcmp(baru.statusMembership, STR_MEMBER) == 0) {
            nomorRantai = hitungNomorRantai(*data, *n, baru.noTelepon,
                                            baru.awalRantai);
        }
        baru.persenDiskon = tentukanPersenDiskon(baru.statusMembership,
                                                 baru.berat, nomorRantai);
        baru.biaya = hitungBiayaAkhir(biayaAwal, baru.persenDiskon);

        /* g. kepadatan dan estimasi */
        padat = cekKepadatanHarian(*data, *n, tanggal, baru.berat, -1);
        hitungEstimasi(baru.waktuMasuk, baru.paket, padat, baru.estimasi);

        /* h. ID, status bayar, simpan ke array dan file */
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

    /* 3. ringkasan */
    printf("\n%d data berhasil ditambahkan.\n", berhasil);
}

/* ===== 18. inputDataPelanggan ===== */
void inputDataPelanggan(char nama[], char telepon[], int *kodePaket,
                        int *kodeJenis, int *berat)
{
    char bufNama[LEN_INPUT] = "";
    char bufTelepon[LEN_INPUT] = "";
    bool valid = false;

    do {
        valid = true;

        /* 1. baca seluruh masukan */
        bacaTeks("Nama          : ", bufNama, LEN_INPUT);
        bacaTeks("Nomor Telepon : ", bufTelepon, LEN_INPUT);
        printf("Paket         : 1. Regular  2. Express  3. Express Kilat\n");
        *kodePaket = bacaAngka("Pilih Paket   : ");
        printf("Jenis Layanan : 1. Cuci Kering  2. Layanan Lengkap\n");
        *kodeJenis = bacaAngka("Pilih Jenis   : ");
        *berat = bacaAngka("Berat (kg)    : ");

        /* 2-3. periksa tiap aturan dan cetak pesan untuk yang dilanggar */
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

        /* 4. ulangi bila ada yang tidak valid */
        if (!valid) {
            printf("Silakan masukkan data kembali.\n\n");
        }
    } while (!valid);

    strcpy(nama, bufNama);
}

/* ===== 19. kuotaPenuh ===== */
bool kuotaPenuh(const Transaksi data[], int n, const char tanggal[],
                const char paket[])
{
    int jumlah = 0;
    int i = 0;

    /* 1. hanya Regular yang dibatasi */
    if (strcmp(paket, NAMA_PAKET[0]) != 0) {
        return false;
    }
    /* 2. hitung transaksi semua paket pada tanggal yang sama */
    for (i = 0; i < n; i++) {
        if (strncmp(data[i].waktuMasuk, tanggal, 10) == 0) {
            jumlah++;
        }
    }
    /* 3. transaksi baru akan menjadi ke-21 atau lebih */
    return jumlah >= KUOTA_REGULAR;
}

/* ===== 20. tawarkanGantiPaket ===== */
bool tawarkanGantiPaket(int *kodePaket)
{
    char jawaban[LEN_INPUT] = "";
    int kode = 0;

    /* 1. ulangi sampai jawaban Y/y atau N/n */
    while (true) {
        bacaTeks("Ganti paket? (Y/N): ", jawaban, LEN_INPUT);
        if (strlen(jawaban) == 1 &&
            (jawaban[0] == 'Y' || jawaban[0] == 'y' ||
             jawaban[0] == 'N' || jawaban[0] == 'n')) {
            break;
        }
        printf("Jawab dengan Y atau N.\n");
    }

    /* 2. N: transaksi dibatalkan oleh pemanggil */
    if (jawaban[0] == 'N' || jawaban[0] == 'n') {
        return false;
    }

    /* 3. Y: pilih Express atau Express Kilat */
    printf("Pilih paket pengganti: 2. Express  3. Express Kilat\n");
    kode = bacaAngka("Pilih Paket   : ");
    while (!validPilihan(kode, 3) || kode < 2) {
        printf("Paket pengganti harus 2 atau 3.\n");
        kode = bacaAngka("Pilih Paket   : ");
    }

    /* 4. simpan kode */
    *kodePaket = kode;
    return true;
}

/* ===== 22. getTarif ===== */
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

/* ===== 24. tentukanPersenDiskon ===== */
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

/* ===== 25. hitungBiayaAwal ===== */
long long hitungBiayaAwal(int berat, int tarif)
{
    return (long long)berat * tarif;
}

/* ===== 26. hitungBiayaAkhir ===== */
long long hitungBiayaAkhir(long long biayaAwal, int persenDiskon)
{
    return biayaAwal * (100 - persenDiskon) / 100;
}

/* ===== 27. cekKepadatanHarian ===== */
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

/* ===== 28. hitungEstimasi ===== */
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

    /* 1. tentukan waktu mulai hitung (WaktuMasuk tidak diubah) */
    if (jam < JAM_BUKA) {
        snprintf(waktuMulai, LEN_WAKTU, "%s %02d:00", tanggalMasuk, JAM_BUKA);
    } else if (jam >= JAM_TUTUP) {
        tambahHari(tanggalMasuk, 1, tanggalMulai);
        snprintf(waktuMulai, LEN_WAKTU, "%s %02d:00", tanggalMulai, JAM_BUKA);
    } else {
        strncpy(waktuMulai, waktuMasuk, LEN_WAKTU - 1);
        waktuMulai[LEN_WAKTU - 1] = '\0';
    }

    /* 2-4. pilih perhitungan menurut paket */
    if (strcmp(paket, NAMA_PAKET[0]) == 0) {
        hitungEstimasiRegular(waktuMulai, padat, estimasi);
    } else if (strcmp(paket, NAMA_PAKET[1]) == 0) {
        hitungEstimasiJamOperasional(waktuMulai, JAM_EXPRESS, estimasi);
    } else {
        hitungEstimasiJamOperasional(waktuMulai, JAM_EXPRESS_KILAT, estimasi);
    }
}

/* ===== 29. hitungEstimasiRegular ===== */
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

/* ===== 30. hitungEstimasiJamOperasional ===== */
void hitungEstimasiJamOperasional(const char waktuMulai[], int durasiJam,
                                  char estimasi[])
{
    struct tm tmMulai = {0};
    int sisaHariIni = 0;
    int sisaDurasi = 0;

    /* 1. pecah waktu mulai, hitung sisa menit hari ini dan durasi */
    sscanf(waktuMulai, "%d-%d-%d %d:%d", &tmMulai.tm_mday, &tmMulai.tm_mon,
           &tmMulai.tm_year, &tmMulai.tm_hour, &tmMulai.tm_min);
    tmMulai.tm_mon -= 1;
    tmMulai.tm_year -= 1900;
    tmMulai.tm_isdst = -1;

    sisaHariIni = JAM_TUTUP * 60 - (tmMulai.tm_hour * 60 + tmMulai.tm_min);
    sisaDurasi = durasiJam * 60;

    /* 2. lompati jam di luar operasional */
    while (sisaDurasi > sisaHariIni) {
        sisaDurasi -= sisaHariIni;
        tmMulai.tm_mday += 1;
        tmMulai.tm_hour = JAM_BUKA;
        tmMulai.tm_min = 0;
        sisaHariIni = (JAM_TUTUP - JAM_BUKA) * 60;   /* 840 menit */
    }

    /* 3-4. tambahkan sisa menit, normalkan, format */
    tmMulai.tm_min += sisaDurasi;
    mktime(&tmMulai);
    strftime(estimasi, LEN_WAKTU, "%d-%m-%Y %H:%M", &tmMulai);
}

/* ===== 31. buatID ===== */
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

/* ===== 32. tambahKeArray ===== */
void tambahKeArray(Transaksi **data, int *n, int *kapData, Transaksi baru)
{
    Transaksi *sementara = NULL;
    int kapasitasBaru = 0;

    /* 1. perbesar array bila penuh */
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

    /* 2-3. salin dan tambah jumlah */
    (*data)[*n] = baru;
    (*n)++;
}
