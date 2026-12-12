# BW16-Valz

Antarmuka OLED untuk melihat jaringan Wi-Fi di sekitar **Ai-Thinker BW16 (RTL8720DN)**. Dari menu layar, kamu bisa memindai jaringan, memfilter hasil berdasarkan pita 2,4 atau 5 GHz, lalu membaca nama jaringan dan kekuatan sinyal dengan tiga tombol navigasi.

Panduan ini mengikuti [sketch OLED di repo](BW16_Scanner/BW16_Deauther.ino). Bagian [wiring](#wiring) menggunakan nama GPIO yang tercetak pada pinout BW16.

## Wiring

Gunakan OLED **SH1106 128 × 64 piksel, I²C empat pin**, yang mendukung catu dan logika 3,3 V. Lepas kabel USB saat merangkai. Ikuti label pada modul OLED karena urutan fisik keempat pinnya dapat berbeda.

| Komponen | Sambungan pada BW16 | Fungsi |
| --- | --- | --- |
| OLED VCC | 3V3 | Catu modul OLED |
| OLED GND | GND | Ground bersama |
| OLED SDA | **PA26 / D8** | Data I²C |
| OLED SCL | **PA25 / D7** | Clock I²C |
| Tombol UP | **PA15 / D9** ↔ tombol ↔ GND | Geser ke atas |
| Tombol DOWN | **PA14 / D10** ↔ tombol ↔ GND | Geser ke bawah |
| Tombol SEL | **PA12 / D12** ↔ tombol ↔ GND | Pilih menu dengan tekan singkat |
| BACK | **PA7 / D0** | Sketch mengasumsikan tombol BOOT bawaan menarik PA7 ke GND saat ditekan. Periksa skema board sebelum memakai tombol ini. |

```mermaid
flowchart TB
    subgraph display["OLED SH1106 · I²C"]
        power["3V3"] --- vcc["VCC OLED"]
        ground["GND"] --- vss["GND OLED"]
        data["PA26 / D8"] --- sda["SDA OLED"]
        clock["PA25 / D7"] --- scl["SCL OLED"]
    end
    subgraph keys["Tombol navigasi · kontak terbuka saat dilepas"]
        up["PA15 / D9"] --- u["UP"] --- common["GND bersama"]
        down["PA14 / D10"] --- d["DOWN"] --- common
        sel["PA12 / D12"] --- s["SEL"] --- common
    end
```

**Tombol aktif LOW.** Gunakan satu kontak *normally open* per tombol. Dalam `setup()`, sketch mengatur input sebagai `INPUT_PULLUP` sehingga tombol yang dilepas dibaca HIGH dan tombol yang ditekan dibaca LOW. Komentar awal file menyebut pull-up eksternal, tetapi konfigurasi aktual juga mengaktifkan pull-up internal. Ketiga tombol boleh berbagi GND. Jalur PA15, PA14, dan PA12 masing-masing tetap terpisah.

**Khusus BACK.** Sketch menetapkan `USE_BOOT_BACK = 1` dan `BTN_BACK = PA7`. Pinout resmi juga mencantumkan PA7 sebagai `UART_LOG_TX`. Gunakan BOOT sebagai BACK hanya setelah memastikan hubungan tombol itu dengan PA7 pada revisi board milikmu. Untuk rangkaian eksternal, cukup pasang UP, DOWN, dan SEL sesuai diagram. [Pinout BW16 dari Realtek](https://amebaiotdocuments.readthedocs.io/en/stable/ambd_arduino/BW16_/getting_started/ambd_getting_started.html) · [Spesifikasi BW16-Kit dari Ai-Thinker](https://docs.ai-thinker.com/_media/bw16-kit_v1.2.3_product_specification_en.pdf)

## Cara menggunakan pemindai

Langkah ini berlaku untuk board yang sudah menjalankan sketch OLED.

1. Beri daya melalui USB. Layar menampilkan pembuka sekitar 1,8 detik, lalu menu utama. Navigasi dilakukan langsung lewat tombol.
2. Untuk menampilkan semua jaringan, biarkan **Band: ALL**. Jika perlu, arahkan kursor ke **Band** dengan **UP/DOWN**, lalu tekan singkat **SEL** untuk berganti antara **ALL**, **2.4G**, dan **5G**.
3. Arahkan kursor ke **Scan Targets** dan tekan singkat **SEL**. Tunggu sampai daftar hasil muncul.
4. Gunakan **UP/DOWN** untuk menggulir. Setiap baris menampilkan pita, SSID, dan batang kekuatan sinyal. Jaringan dengan RSSI tertinggi muncul lebih dulu. Label **5G** di layar berarti Wi-Fi 5 GHz. Nama `<hidden>` menandakan hasil pemindaian dengan SSID kosong.
5. Untuk mengulang pemindaian, kembali ke menu dengan **BACK** jika pemetaan tombol pada board sudah dikonfirmasi, lalu pilih **Scan Targets** lagi.

## Jika hasilnya berbeda

| Gejala | Yang perlu diperiksa |
| --- | --- |
| OLED kosong sejak dinyalakan | Cocokkan tipe SH1106, catu modul, GND, serta pasangan SDA–PA26 dan SCL–PA25. Sketch memakai hardware I²C dan tidak menetapkan pin reset OLED terpisah. |
| Tombol selalu tertekan atau tidak merespons | Putuskan daya, lalu ukur kontinuitas kaki tombol. Gunakan pasangan kaki yang baru terhubung ketika ditekan. Pastikan setiap GPIO hanya terhubung ke GND melalui tombolnya sendiri. |
| Layar menampilkan **No network** | Pilih **Band: ALL**, dekati access point yang diketahui aktif, lalu pindai kembali. Daftar kosong juga bisa terjadi bila hasilnya tersaring oleh pilihan pita. |
| Serial Monitor tidak menanggapi `scan` | Versi OLED ini membaca tombol. Pada konfigurasi `USE_BOOT_BACK = 1`, `setup()` juga melewati `Serial.begin(115200)`. |
| BOOT tidak kembali dari daftar | Periksa hubungan BOOT–PA7 pada skema revisi board. Pemetaan BACK di sketch adalah asumsi hardware. |

## Status GitHub Actions

[Build BW16 Scanner BIN](../../actions/workflows/build-bw16-scanner.yml) adalah workflow manual yang dibuat untuk sketch scanner serial sebelumnya. Pada saat panduan ini ditulis, workflow menunjuk folder `BW16_Scanner`, sementara sketch utama `BW16_Scanner/BW16_Scanner.ino` telah dihapus. Karena itu, workflow tersebut belum dapat digunakan sebagai build terverifikasi untuk versi OLED. Petunjuk penggunaan di atas mengacu pada perilaku kode sumber dan belum diuji pada board fisik.
