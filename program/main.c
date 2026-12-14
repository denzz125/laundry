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