#include "header.h"
void createEmptyListMenu(ListMenu *LM){
	(*LM) = NULL;
}
adrMenu alokasiMenu(string kategori, string nama, float harga, float modal){
	adrMenu menu = (adrMenu)malloc(sizeof(ListM));
	strcpy(menu->kategori, kategori);
	strcpy(menu->namaMenu, nama);
	menu->harga = harga;
	menu->modal = modal;
	menu->next = NULL;
	return menu;
}
void insertLastMenu(ListMenu *LM, string kategori, string namaMenu, float harga, float modal){
	adrMenu dataBaru = alokasiMenu(kategori, namaMenu, harga, modal);
	if((*LM)==NULL){
		(*LM) = dataBaru;
	}else{
		adrMenu temp = (*LM);
		while(temp->next != NULL){
			temp = temp->next;
		}
		temp->next = dataBaru;
	}
}
void createMakan(ListMenu *makan){
	insertLastMenu(&(*makan), "Makan", "Pizza Margherita", 75000.00, 50000.00);
	insertLastMenu(&(*makan), "Makan", "Pizza Pepperoni", 75000.00, 50000.00);
	insertLastMenu(&(*makan), "Makan", "Pizza Cheese Burrata", 115000.00, 95000.00);
	insertLastMenu(&(*makan), "Makan", "Fettucine", 65000.00, 40000.00);
	insertLastMenu(&(*makan), "Makan", "Lasagna", 70000.00, 50000.00);
	insertLastMenu(&(*makan), "Makan", "Gnocchi", 65000.00, 40000.00);
	insertLastMenu(&(*makan), "Makan", "Polenta", 85000.00, 40000.00);
	insertLastMenu(&(*makan), "Makan", "Zuppa Soup", 45000.00, 20000.00);
	insertLastMenu(&(*makan), "Makan", "Risotto", 65000.00, 20000.00);
	insertLastMenu(&(*makan), "Makan", "Ribolita Soup", 70000.00, 30000.00);
}
void createMinum(ListMenu *minum){
	insertLastMenu(&(*minum), "Minum", "Cola", 20000.00, 10000.00);
	insertLastMenu(&(*minum), "Minum", "Air Mineral", 10000.00, 3000.00);
	insertLastMenu(&(*minum), "Minum", "Soda", 25000.00, 15000.00);
	insertLastMenu(&(*minum), "Minum", "Wine", 650000.00, 500000.00);
	insertLastMenu(&(*minum), "Minum", "Fresh Juice", 30000.00, 10000.00);
}
bool cekNamaMenu(ListMenu minum, string namaPesanan){
	if(minum!=NULL){
		if(strcmpi(minum->namaMenu, namaPesanan)==0){
			return true;
		}
		return cekNamaMenu(minum->next, namaPesanan);
	}
	return false;
}
int count(ListParent L, int noMeja){
	adrChild C;
	adrParent P = findParentByMeja(L, noMeja);  
	int count = 0;
	if(P!=NULL){
		if(haveChild(P)){
			C = P->firstChild; 
			while(C!=NULL){
				count++; 
				C = C->next; 
			}
		} 
	}
	return count; 
}
void printKotak(int x, int y, int gotoY){
	int i, j;
	char horizon, vert, pojokIA, pojokAA, pojokIB, pojokAB;
	bg_whiteblack();
	bold();
	horizon = 196;
	vert = 179;
	pojokIA = 218;
	pojokAA = 191;
	pojokIB = 192;
	pojokAB = 217;
	gotoxy(30,gotoY);
	printf("%c", pojokIA);
	for(i=0;i<x-2;i++){ //atas
		gotoxy(30+i+1, gotoY);
		printf("%c", horizon);
	}
	gotoxy(30+x-1, gotoY);
	printf("%c", pojokAA);
	for(i=0;i<x;i++){ //bawah
		gotoxy(30+i, gotoY+y-1);
		printf("%c", horizon);
	}
	gotoxy(30,gotoY+y-1);
	printf("%c", pojokIB);
	for(i=1;i<y-1;i++){ //kiri
		gotoxy(30+0, gotoY+i);
		printf("%c", vert);
	}
	for(i=0;i<y-2;i++){ //kanan
		gotoxy(30+x-1, gotoY+i+1);
		printf("%c", vert);
	}
	gotoxy(30+x-1,gotoY+y-1);
	printf("%c", pojokAB);
}

void kertasPesanan(ListParent L, int noMeja){
	int i, j;
	 
	for(i=0; i <13 ; i++){
		for(j=0; j<33 + count(L, noMeja)-5; j++){
			gotoxy(3+i, 3+j);
			green();printf("%c", 219);reset();
		}
	}
	for(i=0; i<55 ; i++){
		for(j=0; j<33 + count(L, noMeja)-5; j++){
			gotoxy(13+i, 3+j);
			bright_white();printf("%c", 219);reset();
		}
	}
	for(i=0; i<10; i++){
		for(j=0; j<33+count(L, noMeja)-5; j++){
			gotoxy(58+i, 3+j);
			red();printf("%c", 219);reset();
		}
	}
	printKotak(13, 3, 3);
}
void pesanan(ListParent L, int nomorMeja){
	adrChild C;
	adrParent P = findParentByMeja(L, nomorMeja);  
	int y=12;
	if(P!=NULL){
		if(P->firstChild!=NULL){
			C = P->firstChild;
			while(C!=NULL){
				gotoxy(16,y);bg_whiteblack();printf("* %s", C->pesanan.namaPesanan);
				gotoxy(39,y);bg_whiteblack();printf("%d", C->pesanan.jmlPesanan);reset();
				printf("\n");
				C = C->next;
				y+=2;
			}
			gotoxy(19,y);bg_whiteblack();printf("--------''--------");reset();
		}
	}
}
int countM(ListMenu makan, ListMenu minum){
	ListMenu temp1 = makan;
	ListMenu temp2 = minum;
	int count = 0;
	if(temp1!=NULL){
		while(temp1!=NULL){
			count+=1; 
			temp1 = temp1->next; 
		}
	}
	if(temp2!=NULL){
		while(temp2!=NULL){
			count+=1; 
			temp2 = temp2->next; 
		}
	}
	return count; 
}
void printKotak2(int x, int y, int gotoY){
	int i, j;
	char horizon, vert, pojokIA, pojokAA, pojokIB, pojokAB;
	bg_whiteblack();
	horizon = 196;
	vert = 179;
	pojokIA = 218;
	pojokAA = 191;
	pojokIB = 192;
	pojokAB = 217;
	gotoxy(21,gotoY);
	printf("%c", pojokIA);
	for(i=0;i<x-2;i++){ //atas
		gotoxy(21+i+1, gotoY);
		printf("%c", horizon);
	}
	gotoxy(21+x-1, gotoY);
	printf("%c", pojokAA);
	for(i=0;i<x;i++){ //bawah
		gotoxy(21+i, gotoY+y-1);
		printf("%c", horizon);
	}
	gotoxy(21,gotoY+y-1);
	printf("%c", pojokIB);
	for(i=1;i<y-1;i++){ //kiri
		gotoxy(21+0, gotoY+i);
		printf("%c", vert);
	}
	for(i=0;i<y-2;i++){ //kanan
		gotoxy(21+x-1, gotoY+i+1);
		printf("%c", vert);
	}
	gotoxy(21+x-1,gotoY+y-1);
	printf("%c", pojokAB);
}

void kertasMenu(ListMenu makan, ListMenu minum){
	int i, j;
	for(i=0; i <20; i++){
		for(j=0; j<5; j++){
			gotoxy(3+i, 3+j);
			green();printf("%c", 219);reset();
		}
	}
	for(i=0; i<27; i++){
		for(j=0; j<5; j++){
			gotoxy(13+i, 3+j);
			bright_white();printf("%c", 219);reset();
		}
	}
	for(i=0; i<10; i++){
		for(j=0; j<5; j++){
			gotoxy(40+i, 3+j);
			red();printf("%c", 219);reset();
		}
	}
	for(i=0; i<47; i++){
		for(j=0; j< 18 + countM(makan, minum); j++){
			gotoxy(3+i, 8+j);
			brown();printf("%c", 219);reset();
		}
	}
	printKotak2(13, 3, 3);
}
void printMenu(ListMenu makan, ListMenu minum){
    adrMenu temp1 = makan;
    adrMenu temp2 = minum;
	int y = 10;
    while (temp1 != NULL) {
        gotoxy(11,y);brownWhite();printf("%s", temp1->namaMenu);
        gotoxy(34,y);brownWhite();printf("Rp %.2f\n", temp1->harga);
        y+=2;
        temp1 = temp1->next;
    }
    printf("\n");
    while (temp2 != NULL) {
        gotoxy(11,y);brownWhite();printf("%s", temp2->namaMenu);
        gotoxy(34,y);brownWhite();printf("Rp %.2f\n", temp2->harga);
        y+=2;
        temp2 = temp2->next;
    }
}
float hargaMenu_jumlah(ListMenu LM, string menu, int jumlah){

	while(LM != NULL){
		if(strcmpi(LM->namaMenu, menu)==0){
			return (LM->harga * jumlah);
		}
		LM = LM->next;
	}
	return 0;
}
float totalPesanan(adrParent Parent, ListMenu LMakan, ListMenu LMinum){
	float total=0;
	adrChild temp = Parent->firstChild;
	while(temp !=NULL){
		if(cekNamaMenu(LMakan, temp->pesanan.namaPesanan)==true){
			total += hargaMenu_jumlah(LMakan, temp->pesanan.namaPesanan, temp->pesanan.jmlPesanan);
		}else{
			total += hargaMenu_jumlah(LMinum, temp->pesanan.namaPesanan, temp->pesanan.jmlPesanan);
		}
		temp = temp->next;
	}
	return total;
}
float totalDipesan(ListParent L, ListMenu LMakan, ListMenu LMinum){
	float total = 0;
	adrParent temp = L.firstParent;
	while(temp!=NULL){
		total += totalPesanan(temp, LMakan, LMinum);
		temp = temp->next;
	}
	return total;
}
float modalMenu_jumlah(ListMenu LM, string menu, int jumlah){
	while(LM != NULL){
		if(strcmpi(LM->namaMenu, menu)==0){
			float total = (LM->modal * jumlah);
			return total;
		}
		LM = LM->next;
	}
	return 0;
}
float modalParent(adrParent Parent, ListMenu LMakan, ListMenu LMinum){
	float total=0, modal;
	adrChild temp = Parent->firstChild;
	while(temp !=NULL){
		if(cekNamaMenu(LMakan, temp->pesanan.namaPesanan)==true){
			modal = modalMenu_jumlah(LMakan, temp->pesanan.namaPesanan, temp->pesanan.jmlPesanan);
			total += modal;
		}else{
			modal = modalMenu_jumlah(LMinum, temp->pesanan.namaPesanan, temp->pesanan.jmlPesanan);
			total += modal;
		}
		temp = temp->next;
	}
	return total;
}
float totalModal(ListParent L, ListMenu LMakan, ListMenu LMinum){
	float total = 0;
	adrParent temp = L.firstParent;
	while(temp!=NULL){
		total += modalParent(temp, LMakan, LMinum);
		temp = temp->next;
	}
	return total;
}

adrParent findStrukTerkecil(ListParent L, int nomorMeja[], int batas){
	int i;
	adrParent bantu = L.firstParent;
	while(bantu != NULL){ // traversal semua struk (struk pasti urut)
		for(i=0;i<batas;i++){
			if(bantu->struk.noMeja == nomorMeja[i]){ // mencocokkan nomor meja pertama yang ditemukan
				return bantu;
			}
		}
		bantu = bantu->next;
	}
}
void mergeBill(ListParent *L, ListMenu makan, ListMenu minum, int nomor[], int batas){
	int i; 
	adrParent strukTerkecil = findStrukTerkecil(*L, nomor, batas);
	adrChild bantu = strukTerkecil->firstChild;
	adrParent merge;
	
	for(i=0;i<batas;i++){
		if(nomor[i] != strukTerkecil->struk.noMeja){ //selain struk terkecil
			merge = findParentByMeja(*L, nomor[i]);
			adrChild C = merge->firstChild;
			
			while(C != NULL){
				if(findMenuInParent(strukTerkecil, C->pesanan.namaPesanan)==true){
					addJml(&(*L), strukTerkecil->struk.noMeja, C->pesanan.namaPesanan, C->pesanan.jmlPesanan);
				}else{
					insertLastChild(*L, strukTerkecil->struk.noStruk, makePesanan(C->pesanan.namaPesanan, C->pesanan.jmlPesanan, makan, minum));
				}
				C = C->next;
			}
			deleteAtParent(&(*L), merge->struk.noStruk); //menghapus
		}
	}
}
adrMenu findMenu1(ListMenu menu, string namaPesanan){
	if(menu!=NULL){
		if(strcmpi(menu->namaMenu, namaPesanan)==0){
			return menu;
		}
		return findMenu1(menu->next, namaPesanan);
	}
	return NULL;
}
void initTerlaris(Terlaris terlaris[]){
	int i;
	for(i=0;i<30;i++){
		strcpy(terlaris[i].nama, "");
		terlaris[i].jumlah = -1;
	}
}
int findInTerlaris(Terlaris terlaris[], string namaMenu, int jumlah, int batas){
	int i;
	for(i=0;i<batas;i++){
		if(strcmpi(namaMenu, terlaris[i].nama) == 0){
			return i;
		}
	} return -1;
}
Terlaris makeTerlaris(ListMenu makan, ListMenu minum, string nama, int jumlah){
	Terlaris terlaris;
	
	strcpy(terlaris.nama, nama);
	terlaris.jumlah = jumlah;
	
	return terlaris;
}
int hitTerbanyak(ListMenu makan, Terlaris terlaris[], int batas){ // hitung terbanyak untuk 1 kategori
	int i, temp = 0;
	
	for(i=0;i<batas;i++){
		if(cekNamaMenu(makan, terlaris[i].nama)){
			if(terlaris[i].jumlah > temp){
				temp = terlaris[i].jumlah;
			}
		}
	} return temp;
}
void tampilTerbanyak(ListMenu makan, Terlaris terlaris[], int batas){ // print terbanyak untuk 1 kategori
	int i;
	
	for(i=0;i<batas;i++){
		if(cekNamaMenu(makan, terlaris[i].nama)){
			if(terlaris[i].jumlah == hitTerbanyak(makan, terlaris, batas)){
				printf("\n\t- %s %d", terlaris[i].nama, terlaris[i].jumlah); 
			}
		}
	}
}
adrChild findMenu(adrChild C, string namaPesanan){
	if(C !=NULL){
		if(strcmpi(C->pesanan.namaPesanan, namaPesanan)==0){
			return C;
		}
		return findMenu(C->next, namaPesanan);
	}
	return NULL;
}
void showMenu(char menu){
	int a;
	char i;
	gotoxy(5, 2); printf("+----------+--------------------------------+");
	gotoxy(5, 3); printf("+  Nomor  +-+             Menu              +");
	gotoxy(5, 4); printf("+----------+--------------------------------+");
	gotoxy(5, 13); printf("|  ESC");
	gotoxy(16, 13); printf("|  Exit");
	gotoxy(49, 13); printf("|");
	gotoxy(5, 14); printf("+----------+--------------------------------+");
	for(a = 5; a < 13; a++){
		gotoxy(5, a); printf("|");
		gotoxy(49, a); printf("|");
	}
	for(i = '1'; i <= '8'; i++){
		hide_cur();
		if(i == menu){
			color(752);
		}else{
			reset(); 
		}
		gotoxy(9, 4 + (i - '1') + 1);
		printf("%c. %s", i, i == '1' ? "    |  Input Menu Baru" : 
		i == '2' ? "    |  Tampilkan Daftar Pesanan" : 
		i == '3' ? "    |  Input Pesanan" : 
		i == '4' ? "    |  Add Pesanan ke Bill Tertentu" : 
		i == '5' ? "    |  Split Bill" : 
		i == '6' ? "    |  Merge Bill" : 
		i == '7' ? "    |  Bayar Pesanan" : 
		i == '8' ? "    |  Draw Omzet" : "    |  Exit");
	}
	reset(); 
}
bool alrInMenu(ListMenu makan, ListMenu minum, string menuBaru){
	while(makan!=NULL){
		if(strcmpi(makan->namaMenu, menuBaru)==0){
			return true;
		}
		return alrInMenu(makan->next, minum, menuBaru);
	}
	while(minum!=NULL){
		if(strcmpi(minum->namaMenu, menuBaru)==0){
			return true;
		}
		return alrInMenu(makan, minum->next, menuBaru);
	}
}

bool isNewStruk(int nomor[], int batas, int input){
	int i;
	for(i=0;i<batas;i++){
		if(input == nomor[i]){
			return false;
		}
	}
	return true;
}
