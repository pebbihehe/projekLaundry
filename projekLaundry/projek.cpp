#include <iostream>
#include <fstream>
#include <cstdlib>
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

void menu(){
    cout << "=== PROGRAM LAUNDRY ===" << endl;
    cout << "1. Input Data Laundry" << endl;
    cout << "2. Tampil Data Laundry" << endl;
    cout << "3. Cari Data Laundry" << endl;
    cout << "4. Urutkan Data Laundry" << endl;
    cout << "5. Hitung Total Harga Laundry" << endl;
    cout << "6. Hapus Semua Data Laundry" << endl;
    cout << "0. Keluar" << endl;
    cout << "======================" << endl;
    cout << "Pilih menu: ";
}

// fungsi untuk menginput data pelanggan
void dataLaundry(){
	system("cls");
	
    cout << "=== INPUT DATA LAUNDRY ===" << endl;
    cout << "Jumlah data : ";
    cin >> jumlahData;
    cin.ignore();
    cout << endl;

    datapelanggan data[200]; // array untuk menyimpan data pelanggan, maksimal 200 data
    int nlama=bacaFile(data, 200); // membaca data lama dari file, jika ada
    for (int i = 0; i < jumlahData; i++)
    {
        cout << "\nData ke-" << i + 1 << endl;
        
        cout << "Nama Pelanggan     : ";
        getline(cin, data[i].nama);

        cout << "Berat Laundry (kg) : ";
        cin >> data[i].berat;
        cin.ignore();

        cout << "Harga (per kg)     : ";
        cin >> data[i].harga; 
        cin.ignore();
    }
	int total =nlama+jumlahData; // total data setelah penambahan
    simpanFile(data, total); // menyimpan data baru ke file
    
    system("pause");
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
	
    system("pause"); // menunggu user untuk menekan tombol sebelum kembali ke menu
    system("cls"); // membersihkan layar setelah menampilkan data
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
        if (dataCari[i].nama == namaCari){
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
	
	// loop pertama untuk menentukan jumlah putaran sorting
	for(int i=0; i<jumlahData-1; i++){
		//loop kedua untuk membandingkan data yg bersebelahan
		for(int j=0; j<jumlahData-i-1; j++){
			// jika nama di kiri lebih besar dari nama di kanan, maka data ditukar agar urut A-Z
			if(data[j].nama > data[j+1].nama){
				datapelanggan temp = data[j];
				data[j] = data[j+1];
				data[j+1] = temp;
				
				//swap(data[j], data[j+1]); // menukar seluruh isi struct
			}
		}
	}
	
	//cout << "Data berhasil diurutkan!" << endl;
}

void simpanData(){
	ofstream file("laundry.txt");
	
	for (int i=0; i < jumlahData; i++){
		file << data[i].nama << " " << data[i].berat << " " << data[i].harga << endl;
	}
	
	file.close();
	
	cout << "Data berhasil disimpan!" << endl;
}

void bacaFile(){
	ifstream file("laundry.txt");
	
	string nama;
	int berat, harga;
	
	while(file >> nama >> berat >> harga){
		cout << "Nama  : " << nama << endl;
		cout << "Berat : " << berat << " kg" << endl;
		cout << "Harga : Rp. " << harga << endl;
		cout << "=======================" << endl;
	}
	
	file.close();
	
	system("pause");
	system("cls");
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
            break;
        case 3:
            cariDataLaundry();
            break;
        case 4:
            cout<<"Mengurutkan data laundry.."<<endl;
            break;
        case 5:
            cout<<"Hitung total harga laundry"<<endl;
            break;
        case 6:
			break;
        case 0:
            cout<<"Keluar dari program..."<<endl;
            return 0;
            break;
        default:
            cout<<"Pilihan tidak valid, coba lagi!"<<endl;

            system("cls"); // membersihkan layar setelah setiap pilihan
    }
}
while(pilihan != 0);
return 0;

}
