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