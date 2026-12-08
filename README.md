# SISTEM PENDATAAN DAN PENGELOLAAN FURNITUR DI RUANG KELAS KAMPUS
oleh : Naisha Camila Shahnaz kelas 1B MKB 

## Rumusan Masalah
pengelolaan dan pendataan furnitur dalam kapmpus perkuliahan yang kadang tidak memenuhi dengan jumlah murid yang hendak melakukan pembelajaran perkelasan yang menyebabkan kegiatan pembelajaran dalam kampus bagi beberapa mahasiswa/i bisa menjadi tidak efisien.

## Calon Pengguna
Diharapkan para petugas yang terlibat dalam pengelolaan stok furnitur dan pendataannya, dapat juga digunakan oleh mahasiswa ataupun dosen yang hendak memakai kelas diluar jam jadwal.

## Solusi
Tujuan dari sistem basisi ini dengan pengerjaan penyimpanan dtaa furnitur dan pemasukan furnitur, dapat juga memasukkan penggunakan kelas pada jadwal yang sudah ditentukan. Dan dapat mencari furnitur dengan melihat ketersediaannya.

## Batasan
Dalam penggunaan basis sistem percobaan saya, masih belum dapat dilakukan pengurangan dari data total furnitur ketika otomatis meninput jadwal penggunaan kelas, oleh karena itu, penggunaan basis sistem masih tetap melakukan pengurnagan sendiri ketika menginput total furnitur setelah input penggunaan kelas.

## Fitur dan Kerangka Konsep (array of struct, fungsi, sorting, dan search )
Array berfungsi untuk penyimpanan data furnitur dan penggunaan kelas sekaligus. Kapasitas array yang digunakan adalah 100 data agar program bisa mengelola banyak data. struct yang mengelompokkan beberapa informasi menjadi satu kesatuan, furnitur, menyimpan nama dan jumlah furnitur. Penggunaan kelas, menyimpan informasi dosen, matakuliah, jadwal, jumlah mahasiswa, dan furnitur yang digunakan.

## compiler
Program ini dibuat menggunakan bahasa pemrograman C dengan bantuan compiler GCC (GNU Compiler Collection) untuk menerjemahkan kode sumber menjadi program yang dapat dijalankan. 

## Cara Menjalankan
Program dimulai dengan menampilkan menu utama. Pengguna dapat memilih fitur yang tersedia, seperti menambahkan, menampilkan, mencari, dan mengurutkan data furnitur. Data disimpan menggunakan array dan struct, sedangkan setiap proses dijalankan melalui fungsi yang telah dibuat. Program akan terus berjalan sesuai pilihan pengguna hingga pengguna memilih untuk keluar.

## Contoh Penggunaan
Pengguna memasukkan data furnitur, seperti nama furnitur dan jumlah stok. Setealh itu, pengguna dapat melihat daftar inventaris, mencari furnitur berdasarkan nama, atau mengurutkan data berdasarkan jumlah stok. Program juga dapat digunakan untuk mencatat penggunan furnitur di kelas serta memantau ketersediaan stok.

## Keterbatasan Program 
Program masih menggunakan penyimpanan sementara melalui array, sehingga data yang dimasukkan akan hilang ketika program ditutup. Kapasitas data juga terbatas hingga 100 data. Selain itu, program masih berbasis terminal dan belum memiliki tampilan grafis (GUI) maupun database.
## Sumber Pustaka 
https://youtube.com/playlist?list=PLZPZq0r_RZOOzY_vR4zJM32SqsSInGMwe&si=hWZV-BlsvFhd_ghB. 

## Video hasil pemrograman
https://youtu.be/_rIpcKAkYG0?si=Ne4d2Om2ka5tNz96. 
