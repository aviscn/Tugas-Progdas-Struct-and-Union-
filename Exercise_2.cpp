// Memanggil library untuk input (cin) dan output (cout)
#include <iostream> 
// Memanggil library untuk menggunakan tipe data 'string'
#include <string>
// Memanggil library untuk manipulator I/O seperti 'setw' (mengatur lebar) dan 'left' (rata kiri)
#include <iomanip> 
// Memanggil library untuk 'numeric_limits', digunakan dalam validasi input
#include <limits>

// Supaya tidak menggunakan std:: saat menulis cout atau cin
using namespace std;

// Membuat sebuah tipe data struc tuntuk mengelompokkan beberapa variabel
struct studentType {
    string studentFName; // Variabel untuk menyimpan nama depan
    string studentLName; // Variabel untuk menyimpan nama belakang
    int testScore;       // Variabel untuk menyimpan nilai tes berupa angka
    char grade;          // Variabel untuk menyimpan grade atau nilai berupa satu huruf
};

/**
 * Fungsi ini berguna untuk membaca data siswa ke dalam array dari input user.
 * parameter students adalah sebuah array (pointer) ke struct studentType.
 * parameter size adalah jumlah siswa yang akan dibaca.
 */
void readData(studentType students[], int size) {
    // Mencetak '--- Memasukkan Data Siswa ---'
    cout << "--- Memasukkan Data Siswa ---" << endl;

    // Fungsi ini untuk memulai perulangan 'for' sebanyak 'size' kali.
    for (int i = 0; i < size; ++i) {
        // Mencetak siswa ke berapa yang sedang dimasukkan
        cout << "Siswa ke-" << (i + 1) << endl;
        // Meminta user memasukkan nama depan
        cout << "  Masukkan nama depan: ";
        // Membaca input dari user dan menyimpannya di variabel 'studentFName'
        cin >> students[i].studentFName;
        // Meminta user memasukkan nama belakang
        cout << "  Masukkan nama belakang: ";
        // Membaca input dari user dan menyimpannya di variabel 'studentLName'
        cin >> students[i].studentLName;
        // Meminta user memasukkan nilai tes
        cout << "  Masukkan nilai tes (0-100): ";

        /**
         * Melakukan perulangan 'while' yang akan terus berjalan selama inputnya TIDAK valid
         * Kondisi 1: '!(cin >> students[i].testScore)' -> Input bukan angka (misal: "abc")
         * Kondisi 2: 'students[i].testScore < 0'       -> Angka terlalu kecil
         * Kondisi 3: 'students[i].testScore > 100'     -> Angka terlalu besar
        */
        while (!(cin >> students[i].testScore) || students[i].testScore < 0 || students[i].testScore > 100) {
            // Jika input tidak valid, cetak pesan error
            cout << "    Input tidak valid. Masukkan nilai antara 0 dan 100: ";
            // 'cin.clear()' membersihkan status error pada 'cin'
            // (Jika 'cin' error, ia akan berhenti menerima input sampai di-clear)
            cin.clear(); 
            // 'cin.ignore(...)' membuang input salah yang masih ada di "pipa" input
            // Ini mencegah perulangan tak terbatas
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
        }
        
        // Setelah nilai tes valid, inisialisasi grade dengan spasi kosong
        students[i].grade = ' '; 
    }

    // Mencetak 'Pengisian data selesai'
    cout << "Pengisian data selesai." << endl << endl;
}

// Fungsi ini untuk memberikan grade berupa huruf ke setiap siswa.
void assignGrade(studentType students[], int size) {
    // Perulangan untuk memberikan nilai berupa sebuah huruf kepada setiap siswa dalam array
    for (int i = 0; i < size; ++i) {
        // Mengecek nilai siswa dan memberikan nilai berupa sebuah huruf
        if (students[i].testScore >= 90) {
            students[i].grade = 'A'; // Jika 90-100, beri 'A'
        } else if (students[i].testScore >= 80) {
            students[i].grade = 'B'; // Jika 80-89, beri 'B'
        } else if (students[i].testScore >= 70) {
            students[i].grade = 'C'; // Jika 70-79, beri 'C'
        } else if (students[i].testScore >= 60) {
            students[i].grade = 'D'; // Jika 60-69, beri 'D'
        } else {
            students[i].grade = 'F'; // Jika di bawah 60, beri 'F'
        }
    }
}

// Fungsi untuk menentukan nilai tes tertinggi di antara semua siswa.
int findHighestScore(const studentType students[], int size) {
    // Mengasumsikan nilai tertinggi adalah milik siswa pertama
    int highest = students[0].testScore;

    // perulangan 'for' untuk menentukan nilai tertinggi 
    for (int i = 1; i < size; ++i) {
        // memeriksa apakah nilai siswa saat ini lebih besar dari 'highest'
        if (students[i].testScore > highest) {
            // Jika iya, memperbarui 'highest' dengan nilai baru ini
            highest = students[i].testScore;
        }
    }

    // Setelah perulangan selesai, 'highest' akan berisi nilai tertinggi dan mengembalikan nilai 'highest' ke fungsi yang memanggil
    return highest;
}

// Fungsi untuk mencetak nama semua siswa yang mendapatkan nilai tertinggi.
void printHighestScorers(const studentType students[], int size, int highestScore) {
    // Mencetak 'Siswa dengan nilai tes tertinggi' dan disertai nilai tertinggi
    cout << "Siswa dengan nilai tes tertinggi (" << highestScore << "):" << endl;

    // perulangan 'for' untuk memeriksa setiap siswa apakah nilainya sama dengan nilai tertinggi
    for (int i = 0; i < size; ++i) {
        // Memeriksa apakah nilai siswa ini sama dengan nilai tertinggi
        if (students[i].testScore == highestScore) {
            // Jika ya, Mencetak nama mereka dalam format "Nama Belakang, Nama Depan"
            cout << students[i].studentLName << ", " << students[i].studentFName << endl;
        }
    }
}

// Fungsi untuk mencetak data siswa, nilai, dan grade mereka agar sesuai dengan format header.
void printStudentData(const studentType students[], int size) {
    // Mencetak '--- Laporan Nilai Siswa ---'
    cout << "--- Laporan Nilai Siswa ---" << endl;
    /*
     * Mencetak header data
     * 'left' untuk membuat teks rata kiri
     * 'setw(30)' untuk mengatur lebar kolom "Nama Siswa" menjadi 30 karakter
    */
    cout << left << setw(30) << "Nama Siswa" 
         // mengatur lebar kolom "Nilai" menjadi 10 karakter
         << setw(10) << "Nilai" 
         // mengatur lebar kolom "Grade" menjadi 7 karakter
         << setw(7) << "Grade" << endl;

    // 'string(47, '-')' untuk membuat string yang berisi 47 karakter '-'
    cout << string(47, '-') << endl;

    // Perulangan 'for' untuk mencetak data setiap siswa
    for (int i = 0; i < size; ++i) {
        // Membuatbuat variabel 'fullName' untuk menggabungkan nama dengan format: "Nama Belakang, Nama Depan"
        string fullName = students[i].studentLName + ", " + students[i].studentFName;
        // Mencetak data siswa sesuai dengan headernya
        // mencetak 'nama depan, nama belakang'
        cout << left << setw(30) << fullName
            // Mencetak nilai berupa angka
             << setw(10) << students[i].testScore
             // mencetak nilai berupa sebuah huruf
             << setw(7) << students[i].grade << endl;
    }
}

// Fungsi main sebagai titik awal eksekusi program.
int main() {
    // Mendeklarasikan variabel 'studentList' bukan sebagai array, tapi POINTER. 
    // variabel ini akan menyimpan alamat memori (tempat array kita akan dibuat nanti).
    studentType* studentList; 
    // Variabel untuk menyimpan jumlah siswa yang diinginkan user
    int classSize;
    // Variabel untuk menyimpan nilai tertinggi setelah ditemukan
    int highestTestScore;
    // Meminta user untuk memasukkan jumlah siswa
    cout << "Masukkan jumlah siswa: ";
    
    // Perulangan validasi, mirip dengan yang ada di 'readData' untuk memastikan user memasukkan angka (bukan teks) dan angka itu > 0
    while (!(cin >> classSize) || classSize <= 0) {
        // Mencetak 'Input tidak valid. Masukkan angka positif: '
        cout << "Input tidak valid. Masukkan angka positif: ";
        // Membersihkan status erorr
        cin.clear();
        // Membersihkan buffer input
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // 'new studentType[classSize]' adalah perintah untuk "meminjam" memori dari sistem (di 'heap') yang cukup untuk 'classSize' siswa.
    // Alamat dari memori yang dipinjam itu disimpan di pointer 'studentList'.
    studentList = new studentType[classSize];
    // Memanggil 'readData' untuk mengisi array 'studentList'
    // 'classSize' dikirim untuk memberi tahu 'readData' berapa banyak siswa yang harus dibaca
    readData(studentList, classSize);
    // Memanggil 'assignGrade' untuk menghitung dan mengisi grade
    assignGrade(studentList, classSize);
    // Memanggil 'printStudentData' untuk mencetak laporan lengkap
    printStudentData(studentList, classSize);
    // 'cout << endl;' hanya menambahkan baris baru agar output lebih rapi
    cout << endl; 
    // Memanggil 'findHighestScore' dan simpan hasilnya di 'highestTestScore'
    highestTestScore = findHighestScore(studentList, classSize);
    // Memanggil 'printHighestScorers', berikan nilai tertinggi yang baru saja kita temukan
    printHighestScorers(studentList, classSize, highestTestScore);
    // 'delete[] studentList;' "mengembalikan" memori yang kita pinjam dengan 'new[]'.
    delete[] studentList;
    // 'studentList = nullptr;' mengatur pointer agar tidak menunjuk ke mana-ana.
    studentList = nullptr; 
    // 'return 0;' memberi tahu sistem operasi bahwa program selesai tanpa error.
    return 0;
}