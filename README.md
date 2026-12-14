# Aplikasi Laundry (C)

Aplikasi konsol berbahasa C untuk mengelola transaksi laundry: input transaksi, perhitungan biaya dan estimasi selesai, membership, serta rekapitulasi. Data disimpan di file teks, jadi tidak butuh database.

Proyek tugas kelompok, dibuat modular (55 modul: 32 prosedur dan 23 fungsi) dan memakai array dinamis (`malloc`/`realloc`).

## Fitur

Menu utama:

1. **Input Data**: tambah satu atau beberapa transaksi sekaligus.
2. **Update Data**:
   - berdasarkan ID transaksi (ubah nama, nomor telepon, jenis layanan, berat, atau status pembayaran; biaya dan estimasi dihitung ulang bila jenis atau berat berubah);
   - berdasarkan nomor telepon (bayar membership).
3. **Show Data**: tampilkan seluruh data, filter berdasarkan kondisi (paket, jenis, status membership, status bayar, tanggal), rekapitulasi pendapatan, dan Group By nomor telepon.
4. **Keluar Program**.

## Ketentuan layanan

**Tarif per kg**

| Paket | Cuci Kering | Layanan Lengkap |
|---|---|---|
| Regular | Rp7.000 | Rp9.000 |
| Express | Rp12.000 | Rp15.000 |
| Express Kilat | Rp15.000 | Rp18.000 |

**Jam operasional:** 07:00 sampai 21:00 (14 jam per hari). Transaksi sebelum 07:00 dihitung mulai 07:00 hari yang sama, dan transaksi pada 21:00 atau lebih dihitung mulai 07:00 hari berikutnya.

**Estimasi selesai**

- Regular: 3 hari kalender, menjadi 4 hari bila total berat pada tanggal itu lebih dari 100 kg.
- Express: 24 jam operasional.
- Express Kilat: 8 jam operasional.

**Kuota Regular:** maksimal 20 transaksi per hari. Bila penuh, pelanggan ditawari pindah ke Express atau Express Kilat.

**Diskon** (urutan pemeriksaan):

1. Member pada transaksi kelipatan 5 dalam satu rantai membership: gratis (100%).
2. Member: 10%.
3. Non member dengan berat lebih dari 5 kg: 5%.
4. Lainnya: 0%.

**Membership:** Rp20.000 untuk 30 hari. Bila diperpanjang saat masih aktif, periode baru dimulai sehari setelah periode lama berakhir dan rantai tetap berlanjut. Bila sudah berakhir atau belum pernah menjadi member, periode dimulai hari ini dan rantai baru dibuat.

## Cara kompilasi dan menjalankan

Butuh compiler C (GCC atau kompatibel).

```bash
gcc -std=c99 -Wall -Wextra laundry.c -o laundry
./laundry
```

Di Windows (MSYS2/MinGW) hasilnya `laundry.exe`.

Saat pertama dijalankan, `data.txt` dan `member.txt` dibuat otomatis lengkap dengan baris header.

## Format file data

Kolom dipisahkan karakter `|`. Tanggal berformat `DD-MM-YYYY`, waktu `DD-MM-YYYY HH:MM`.

`data.txt` (16 kolom):

```
ID|Nama|NoTelepon|Paket|Jenis|Berat|TarifPerKg|PersenDiskon|Biaya|StatusBayar|WaktuMasuk|Estimasi|StatusMembership|MulaiMember|AkhirMember|AwalRantai
```

`member.txt` (6 kolom):

```
NoTelepon|TanggalBayar|Biaya|MulaiMember|AkhirMember|AwalRantai
```

Contoh:

```
L001|Deny Azis|0811|Regular|Cuci Kering|4|7000|0|28000|Belum Lunas|12-12-2026 09:30|15-12-2026 09:30|None|||
```

Catatan format: ID berbentuk `L001`, `L002`, dan seterusnya; nomor telepon disimpan sebagai digit saja (1 sampai 13 digit); nama maksimal 24 karakter dan karakter `|` diganti `/`. Perubahan data lewat Update ditulis ulang ke `data.txt` melalui file sementara `data.tmp`.

## Struktur kode

Seluruh program ada dalam satu file, `laundry.c`, yang disusun per bagian:

| Bagian di `laundry.c` | Isi |
|---|---|
| Header dan deklarasi | Konstanta, struktur data, prototipe fungsi |
| Tanggal | Waktu sekarang, tambah hari, perbandingan tanggal |
| Update Data dan Membership | Update berdasarkan ID, bayar membership, baca dan tulis `member.txt` |
| Input Transaksi dan Perhitungan | Input, validasi, tarif, diskon, biaya, estimasi |
| Show Data | Tampilan data, filter, rekapitulasi, Group By |
| Program utama | Menu utama, pembacaan `data.txt`, keluar program |

