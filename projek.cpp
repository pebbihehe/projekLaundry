#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cctype>
using namespace std;

struct datapelanggan {
    string nama;
    int berat;
    int harga;
};

datapelanggan data[100];
int jumlahData = 0;

int bacaFile(datapelanggan data[], int maxData) {
    ifstream file("laundry.txt");
    if (!file){
        cout << "[Err] belum ada data!" << endl;
        return 0; 
    }
int n=0;
string nama;
string berat, harga;
while(getline(file, data[n].nama, '|') && 
      getline(file, berat, '|') && 
      getline(file, harga)){
    data[n].berat = stoi(berat);
    data[n].harga = stoi(harga);
    n++;
}
file.close();
return n;
}

void simpanFile(datapelanggan data[], int n) {
    ofstream file("laundry.txt");
    for (int i = 0; i < n; i++){
        file << data[i].nama << "|" 
             << data[i].berat << "|" 
             << data[i].harga << endl;
    }
    file.close();
}

void tampilSimpanan(){
    ifstream file("simpan-laundry.txt");
    if (!file){
        cout << "[Err] belum ada data!" << endl;
        return; 
    }
    string line;
    while (getline(file, line)){
        cout << line << endl;
    }
    file.close();
}


void menu(){
    cout << "=== PROGRAM LAUNDRY ===" << endl;
    cout << "1. Input Data Laundry" << endl;
    cout << "2. Tampil Data Laundry" << endl;
    cout << "3. Cari Data Laundry" << endl;
    cout << "4. Urutkan Data Laundry" << endl;
    cout << "5. Hitung Total Harga Laundry" << endl;
    cout << "6. Hapus Semua Data Laundry" << endl;
    cout << "7. Buat Laporan " << endl;
    cout << "8. Exit" << endl;  
    cout << "======================" << endl;
    cout << "Pilih menu: ";
}

// fungsi untuk menginput data pelanggan
void dataLaundry(){
	system("cls");
	
    cout << "=== INPUT DATA LAUNDRY ===" << endl;
    cout << "Jumlah data : ";
    while(!(cin >> jumlahData)){
        cout << "Input harus berupa angka!" << endl;
        cout << "[Masukkan ulang] Jumlah Data: ";

        cin.clear();
        cin.ignore(1000, '\n');
    }

    cin.ignore(); // membersihkan buffer setelah membaca jumlah data
    cout << endl;

    datapelanggan data[200]; // array untuk menyimpan data pelanggan, maksimal 200 data
    int nlama=bacaFile(data, 200); // membaca data lama dari file, jika ada
    for (int i = nlama; i < nlama + jumlahData; i++)
    {
        cout << "\nData ke-" << (i - nlama + 1) << endl;
        
        cout << "Nama Pelanggan     : ";
        getline(cin >> ws, data[i].nama);

        cout << "Berat Laundry (kg) : ";
        while(!(cin >> data[i].berat)){

            cout << "Input harus berupa angka!" << endl;
            cout << "[Masukkan ulang] Berat Laundry (kg) : ";

            cin.clear();
            cin.ignore(1000, '\n');
        }

        cout << "Harga (per kg)     : ";
        while(!(cin >> data[i].harga)){

            cout << "Input harus berupa angka!" << endl;
            cout << "[Masukkan ulang] Harga (per kg) : ";

            cin.clear();
            cin.ignore(1000, '\n');
        }
    }

	int total =nlama+jumlahData; // total data setelah penambahan
    simpanFile(data, total); // menyimpan data baru ke file
    
    system("pause"); // menunggu user untuk menekan tombol sebelum kembali ke menu
    system("cls"); // membersihkan layar setelah input data
}


// fungsi untuk menampilkan data yang telah dimasukkan
void tampilDataLaundry(){
	system("cls");
	
    cout << "=== DATA LAUNDRY ===" << endl;
    
    ifstream file("laundry.txt");
    
    if (!file){
		cout << "[Err] Data masih kosong!" << endl;
		system("pause");
		system("cls");
		return;
	}
    
    string nama, harga, berat;
	int no = 1;
	
	while(getline(file, nama, '|') && getline(file, berat, '|') 
		  && getline(file, harga)){
		cout << "\nData ke-" << no++ << endl;
		cout << "Nama Pelanggan    : " << nama << endl;
		cout << "Berat (kg)        : " << berat << endl;
		cout << "Harga (per kg)    : " << harga << endl;
	}
	
	file.close();
	
	if (no == 1){
		cout << "[Err] Data masih kosong!" << endl;
	}

   // system("pause"); // menunggu user untuk menekan tombol sebelum kembali ke menu
   // system("cls"); // membersihkan layar setelah menampilkan data
}

string toLower(string text){
    for (size_t i = 0; i < text.length(); i++){
        text[i] = tolower(text[i]);
    }

    return text;
}

// Fungsi untuk mencari data laundry berdasarkan nama pelanggan
void cariDataLaundry(){
	system("cls");
	
	
	datapelanggan dataCari[200];
	int n = bacaFile(dataCari, 200);

    if (n == 0){
        cout << "[Err] Data masih kosong!" << endl;
        system("pause");
        system("cls");
        return;
    }

	
	string namaCari;
	
	cout << "=== CARI PELANGGAN ===" << endl;
	cout << "Masukkan nama pelanggan yang ingin dicari: ";
	getline(cin >> ws, namaCari); 

    bool ditemukan = false;
    
    // proses searching berdasarkan nama pelanggan
    for (int i = 0; i < n; i++){
        if (toLower(dataCari[i].nama) == toLower(namaCari)){
			cout << "\nData ditemukan!" << endl;
            cout << "Nama: " << dataCari[i].nama << endl;
            cout << "Berat: " << dataCari[i].berat << " kg" << endl;
            cout << "Harga: " << dataCari[i].harga << " per kg" << endl;
            
            ditemukan = true;
            break; // keluar dari loop setelah menemukan data
        }
    }
    if(!ditemukan){
        cout<<"Data laundry dengan nama " << namaCari << " tidak ditemukan..." << endl;
    }
    system("pause"); // menunggu user untuk menekan tombol sebelum kembali ke menu
    system("cls"); // membersihkan layar setelah mencari data
}

void urutDataLaundry(){
    system("cls");

    datapelanggan data[200];
    int n = bacaFile(data, 200); // membaca data dari file ke array
    if (n == 0){
        cout << "[Err] Data masih kosong!" << endl;
        system("pause");
        system("cls");
        return;
    }


	// loop pertama untuk menentukan jumlah putaran sorting
	for(int i=0; i<n-1; i++){
		//loop kedua untuk membandingkan data yg bersebelahan
		for(int j=0; j<n-i-1; j++){
			// jika nama di kiri lebih besar dari nama di kanan, maka data ditukar agar urut A-Z
			if(data[j].nama > data[j+1].nama){
				datapelanggan temp = data[j];
				data[j] = data[j+1];
				data[j+1] = temp;
				
				//swap(data[j], data[j+1]); // menukar seluruh isi struct
			}
		}
	}

    simpanFile(data, n); // menyimpan data yang sudah diurutkan ke file
    cout << "Data setelah diurutkan berdasarkan nama pelanggan (A-Z)!" << endl;
    for (int i=0; i<n; i++){
        cout<< "Data ke-" << i + 1 << endl;
        cout<< "Nama Pelanggan    : " << data[i].nama << endl;
        cout<< "Berat (kg)        : " << data[i].berat << endl;
        cout<< "Harga (per kg)    : " << data[i].harga << endl;
        cout << "-----------------------------" << endl;
    }
	
	cout << "Data berhasil diurutkan!" << endl;
}

int hitungTotalHarga(){
    datapelanggan data[200];
    int n = bacaFile(data, 200); // membaca data dari file ke array
    if (n == 0){
        cout << "[Err] Data masih kosong!" << endl;
        system("pause");
        system("cls");
        return 0;
    }
    
    int totalHarga = 0;
    
    for (int i = 0; i < n; i++){
        totalHarga += data[i].berat * data[i].harga; // menghitung total harga dengan mengalikan berat dan harga per kg
    }
    
    return totalHarga;
    
}

void hapusDataLaundry(){

    char yakin;

    cout << "WARNING: Menghapus semua data laundry akan menghilangkan seluruh informasi pelanggan yang telah disimpan!" << endl;
    cout << "Apakah Anda yakin ingin menghapus semua data laundry? (y/n): ";
    cin >> yakin;

    if (yakin == 'y' || yakin == 'Y') {
        ofstream file("laundry.txt", ios::trunc); // membuka file dengan mode trunc untuk menghapus semua isi
        file.close();
    
        cout << "Semua data laundry berhasil dihapus!" << endl;

    } else {
        cout << "Penghapusan data dibatalkan. Kembali ke menu..." << endl;

    }
    
    system("pause"); // menunggu user untuk menekan tombol sebelum kembali ke menu
    system("cls"); // membersihkan layar setelah menghapus data
}

void simpanData(){
    datapelanggan data[200];
    int n=bacaFile(data, 200); // membaca data dari file ke array
    if (n == 0){
        cout << "[Err] Data masih kosong!" << endl;
        system("pause");
        system("cls");
        return;
    }

	ofstream filesimpan("simpan-laundry.txt");
	filesimpan << "=== LAPORAN DATA LAUNDRY ===" << endl;
    filesimpan << "Jumlah data: " << n << endl;
	for (int i=0; i < n; i++){
		filesimpan << "Nama  : " << data[i].nama
                   << " | Berat: " << data[i].berat << " kg"
                   << " | Harga: Rp. " << data[i].harga << " per kg" << endl;
    }
	filesimpan <<"Total Harga Laundry: Rp. " << hitungTotalHarga() << endl;
	filesimpan.close();

    
	
	cout << "Data berhasil disimpan!" << endl;

    system("pause"); // menunggu user untuk menekan tombol sebelum kembali ke menu
    system("cls"); // membersihkan layar setelah menyimpan data 
}

int main() {
int pilihan;
do {
    menu();
    cin>>pilihan;
    switch(pilihan){
        case 1:
            dataLaundry();
            break;
        case 2:
            tampilDataLaundry();
            system("pause"); // menunggu user untuk menekan tombol sebelum kembali ke menu
            system("cls"); // membersihkan layar setelah menampilkan data
            break;
        case 3:
            cariDataLaundry();
            break;
        case 4:
            urutDataLaundry();
            system("pause"); // menunggu user untuk menekan tombol sebelum kembali ke menu
            system("cls"); // members
            break;
        case 5:{
            tampilDataLaundry(); // menampilkan data sebelum menghitung total harga
            int total = hitungTotalHarga();

            cout << "===============================================" << endl;
            cout << "Total Pendapatan Laundry (berih): Rp. " << total << endl;
            system("pause"); // menunggu user untuk menekan tombol sebelum kembali ke menu
            system("cls"); // membersihkan layar setelah menampilkan total harga    
            break;
        }
        case 6:
			hapusDataLaundry();
			break;
        case 7:{
            system("cls");
            tampilSimpanan(); // menampilkan isi file laporan setelah menyimpan data
            simpanData();
            break;
        }
        case 8:
            cout << "Terima kasih telah menggunakan program laundry! Keluar program..." << endl;
            break;

        default:
            cout<<"Pilihan tidak valid, coba lagi!"<<endl;

            system("cls"); // membersihkan layar setelah setiap pilihan
    }
}

while(pilihan != 8); // program akan terus berjalan sampai user memilih opsi 8 untuk keluar
return 0;

}
