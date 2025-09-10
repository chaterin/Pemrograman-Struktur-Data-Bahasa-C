#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

typedef char string[50];

typedef struct tChild* adrChild;
typedef struct tParent* adrParent;
typedef struct tListM *adrMenu;
typedef struct tListM *ListMenu;

typedef struct{
	int jam, menit, detik;
	int tanggal, bulan, tahun;
}Waktu;
typedef struct { // menu makanan dan minuman
    string namaPesanan;
    float modal;
    float hargaJual;
    int jmlPesanan;
} Pesanan; //DataChild
typedef struct { // struk pesanan
    string namaPembeli, status;
    int noStruk;
    int noMeja;
    float total;
    Waktu waktu;
} Struk; //DataParent
typedef struct tChild { // daftar pesanan dalam 1 struk
    Pesanan pesanan;
    
    adrChild next; 
} Child;
typedef struct tParent { // struk pelanggan
	Struk struk;
	
    adrParent next;
    adrChild firstChild; 
} Parent;
typedef struct { // struk pertama dalam daftar
    adrParent firstParent;
} ListParent;
typedef struct tListM{//recursive
	string namaMenu;
	string kategori;
	float modal;
	float harga;
	adrMenu next;
}ListM;

typedef struct{
	string nama;
	int jumlah;
}Terlaris;
//Febian Nurwanto 230712301
// Chaterina Olivia Putri Sugiarto 230712313
// Pauline Tandianto 230712297
// Rafael Venansius Anastasios Devin (230712404)
//sourceParent
void createEmpty(ListParent *L);
bool isEmpty(ListParent L);
bool haveChild(adrParent ap);
adrParent alokasiParent(Struk data);
adrParent findParent(ListParent L, int noStruk);
adrParent findParentByMeja(ListParent L, int noMeja);
Struk makeParent(ListParent L, string namaPembeli, int noStruk);
void insertFirstParent(ListParent *L, Struk data);
void insertLastParent(ListParent *L, Struk data);
void deleteFirstParent(ListParent *L);
void deleteAtParent(ListParent *L, int noStruk);
void printParent(ListParent L, int nomorMeja);
bool is2Parent(ListParent L);
bool findMenuInParent(adrParent Parent, string namaMenu);
void addJml(ListParent *L, int noMeja, string namaMenu, int jumlah);

// sourceMenu
void createEmptyListMenu(ListMenu *LM);
adrMenu alokasiMenu(string kategori, string nama, float harga, float modal);
void createMakan(ListMenu *makan);
void createMinum(ListMenu *minum);
void insertLastMenu(ListMenu *LM,string kategori, string namaMenu, float harga, float modal);
bool cekNamaMenu(ListMenu minum, string namaPesanan);
int count(ListParent L, int noMeja);
void kertasPesanan(ListParent L, int noMeja);
void printKotak(int x, int y, int gotoY);
void printKotak2(int x, int y, int gotoY);
void pesanan(ListParent L, int nomorMeja);
void printMenu(ListMenu makan, ListMenu minum);
adrChild findMenu(adrChild C, string namaPesanan);
int countM(ListMenu makan, ListMenu minum);
void kertasMenu(ListMenu makan, ListMenu minum);
float totalPesanan(adrParent Parent, ListMenu LMakan, ListMenu LMinum);
float hargaMenu_jumlah(ListMenu LM, string menu, int jumlah);
float totalDipesan(ListParent L, ListMenu LMakan, ListMenu LMinum);
float modalMenu_jumlah(ListMenu LM, string menu, int jumlah);
float modalParent(adrParent Parent, ListMenu LMakan, ListMenu LMinum);
float totalModal(ListParent L, ListMenu LMakan, ListMenu LMinum);
float hargaMenu(ListMenu makan, ListMenu minum, string nama); 
adrParent findStrukTerkecil(ListParent L, int nomorMeja[], int batas);
void initTerlaris(Terlaris terlaris[]);
int findInTerlaris(Terlaris terlaris[], string namaMenu, int jumlah, int batas);
Terlaris makeTerlaris(ListMenu makan, ListMenu minum, string nama, int jumlah);
int hitTerbanyak(ListMenu makan, Terlaris terlaris[], int batas);
void tampilTerbanyak(ListMenu makan, Terlaris terlaris[], int batas);
adrMenu findMenu1(ListMenu menu, string namaPesanan);
void mergeBill(ListParent *L, ListMenu makan, ListMenu minum, int nomor[], int batas);
bool alrInMenu(ListMenu makan, ListMenu minum, string menuBaru);
void showMenu(char menu);
adrChild findMenu(adrChild C, string namaPesanan);
bool isNewStruk(int nomor[], int batas, int input); 

Waktu systemDate();
void borderMenu(int urutan, int x, int y, string kata);
void highlightMenu(int a, int b, int c, int d);
void tampilMenu(int menu);
void color(int warna);


void printRiwayat(ListParent riwayat, ListMenu makan, ListMenu minum);




// sourceChild
Pesanan makePesanan(string namaPesanan, int jmlPesanan, ListMenu makan, ListMenu minum);
adrChild alokasiChild(Pesanan data);

void insertFirstChild(ListParent L, int noStruk, Pesanan data);
void insertLastChild(ListParent L, int noStruk, Pesanan data);
void deleteFirstChild(ListParent L, int noStruk);
void deleteLastChild(ListParent L, int noStruk);
void deleteAtChild(ListParent L, int noStruk, string namaPesanan);
void deleteAllChild(adrParent parent);
void printChild(adrChild child);
void printAllChild(adrParent parent);

//sourceLogin
void gotoxy(int x, int y);
void hide_cur();
void red();
void kuning();
void biru();
void ungu();
void green();
void reset();
void jingga();
void white();
void magenta();
void bg_white();
void black_white();
void bright_white();
void bg_whiteblack();
void bg_whitejingga();
void dark_red();
void bold();
void bg_red();
void bg_purple();
void bright_green();
void bright_purple();
void underline();
void invert();
void dim();
void drawBorder(int x, int y);
void printLoginPage();
void printKotakUsnPass(int x, int y, int gotoY);
void printKotakLogin(int x, int y, int gotoY);

void initTempStruk(adrParent temp[], int max);
adrParent findStrukTerkecil(ListParent L, int nomorMeja[], int batas);

