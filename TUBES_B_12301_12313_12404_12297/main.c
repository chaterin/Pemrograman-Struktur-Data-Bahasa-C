#include "header.h"

int main(int argc, char *argv[]) {
	ListParent L, temp, riwayat;
	createEmpty(&L);
	createEmpty(&riwayat);
	int noStruk=1, jml, noMeja, i, jumlah, countMenu, ch;
	int terkecil, search, nomor[50], x; 
	string namaMenu, namaPembeli, temp2, confirm;
	string menuBaru, kategori;
	float harga, modal;
	char menu;
	float uang, total = 0, kembalian;
	ListMenu makan, minum;
	createEmptyListMenu(&makan);
	createEmptyListMenu(&minum);
	createMakan(&makan);
	createMinum(&minum);
	adrChild tempChild, matchMenu; 
	adrParent Parent, parent2, find, search2;
	adrMenu makan1, minum1;
	int j, y, add, split; 
	Terlaris terlaris[30];
	int batas = 0;
	initTerlaris(terlaris);
	srand(time(NULL));
	hide_cur();
	do{
		system("cls");
		hide_cur();
		drawBorder(35,30);
		gotoxy(50,5);jingga();printf("*************************\n");reset(); 
		gotoxy(49,6);printf("*  ITALIAN CAFE & KITCHEN  *\n");
		gotoxy(50,7);jingga();printf("*************************\n");reset();
		gotoxy(49,8);bold();printf("         LA GRANDE        \n");reset();
		gotoxy(49,9);green();printf("    -------------------    \n");
		gotoxy(61,10);green();printf("%c", 219);
		gotoxy(62,10);reset();printf("%c", 219);
		gotoxy(63,10);red();printf("%c\n", 219);reset();
		gotoxy(49,11);red();printf("         ESTD 2016         \n");reset();
		gotoxy(50,12);printf("*************************\n");
		printLoginPage();
		x=51;
		for(i=0;i<3;i++){
			for(j=0;j<24;j++){
				gotoxy(x, 19+i);
				if(i==0 && j==0) {
					printf("%c", 201);x++;
				}
				else if(i==2 && j==0){
					printf("%c", 200);x++;
				}
				else if(i==0 && j==23){
					printf("%c", 187);x++;
				}
				else if(i==2 && j==23){
					printf("%c", 188);x++;
				}
				else if(i==0 || i==2){
					printf("%c", 205);x++;
				}
				else if(i==1 && j==0){
					printf("%c", 186); x++;
				}
				else if(i==1 && j==23){
					gotoxy(51+23, 19+i);printf("%c", 186); x++;
				}
			}
			x = 51;
		}
		x = 53;
		for(i=0; i<20; i++){
			gotoxy(x++,20);printf("%c", 219);
			Sleep(100);
		}
		reset();
		menu = getche();
	}while(menu!=13); //enter
		system("cls");
		hide_cur();
		reset();
		showMenu(menu);
		menu = '1';
		do{
			
			showMenu(menu);
			ch = _getch();
			if(ch == 80){ //Arrow down
				if(menu < '8'){
					menu++;
				}else{
					menu = '1';
				}
			}else if(ch == 72){ //Arrow up
				if(menu > '1'){
					menu--;
				}else{
					menu = '8';
				}
			}else if(ch == 13){ //Enter
				system("cls");
					switch(menu){ //buat kodenya aj dulu, tampilan stelah kode bener
				case 49 : //buat menu baru
					kertasMenu(makan, minum);
					gotoxy(13,4);bg_whiteblack();printf("        * LA GRANDE *     \n");reset();
					gotoxy(18,6);bg_whitejingga();printf("ITALIAN RESTAURANT");reset();
					gotoxy(18,7);bg_whiteblack();printf("------------------\n");
					printMenu(makan, minum);
					reset();
					y = 6;
					do{
						gotoxy(52, y++);printf("Menu Baru	: "); fflush(stdin); gets(menuBaru);y++;
						if(strlen(menuBaru)==0){
							gotoxy(57, y++);printf("[!] Invalid [!]\n");y++;
						}else if(alrInMenu(makan, minum, menuBaru)==true){
							gotoxy(57, y++);printf("[!] Nama Menu Tidak Boleh Sama [!]\n");y++;
						}
					}while(strlen(menuBaru)==0 || alrInMenu(makan, minum, menuBaru)==true);
					
					do{
						gotoxy(52, y++);printf("Kategori Menu	: "); fflush(stdin); gets(kategori);y++;
						if(strcmpi(kategori, "makan")!=0 && strcmpi(kategori, "minum")!=0){
							gotoxy(57, y++);printf("[!] Invalid Category [!]\n");y++;
						}
					}while(strcmpi(kategori, "makan")!=0 && strcmpi(kategori, "minum")!=0);
					
					do{
						gotoxy(52, y++);printf("Harga Jual	: Rp "); scanf("%f", &harga);y++;
						if(harga < 0){
							gotoxy(57, y++);printf("[!] Invalid Price [!]\n");y++;
						}
					}while(harga < 0);
					
					do{
						gotoxy(52, y++);printf("Modal	: Rp "); scanf("%f", &modal);y++;
						if(modal < 0 || modal > harga){
							gotoxy(57, y++);printf("[!] Invalid Cost [!]\n");y++;
						}
					}while(modal < 0 || modal > harga);
					if(strcmpi(kategori, "makan")==0){
						insertLastMenu(&makan, kategori, menuBaru, harga, modal);
					}else{
						insertLastMenu(&minum, kategori, menuBaru, harga, modal);
					}
					gotoxy(57, y++);printf("[~] Menu %s berhasil ditambahkan [~]", menuBaru);y++;
				break;
				case 50 : 
					if(isEmpty(L)){
						printf("\n\t\t[!] Belum Ada Struk Aktif [!]");
						break;
					}
					tampilNoMeja(L);
					reset();
					gotoxy(3,2);printf("Masukkan Nomor Meja yang ingin Ditampilkan: ");scanf("%d", &noMeja);
					Parent = findParentByMeja(L, noMeja);
					
					
					if(Parent == NULL){
						printf("\n\t\t[!] Nomor Meja Tidak Ditemukan [!]");
					}else{
						kertasPesanan(L, noMeja);
						gotoxy(23,4);bg_whiteblack();printf("       * LA GRANDE *     \n");reset();
						gotoxy(27,6);bg_whitejingga();printf("ITALIAN RESTAURANT");reset();
						gotoxy(29,8);bg_whiteblack();printf("Nomor Struk : %d", Parent->struk.noStruk);
						gotoxy(16,9);bg_whiteblack();printf("---------------------------------------\n");
						gotoxy(16,10);bg_whiteblack();printf("Nama Pembeli	: %s", Parent->struk.namaPembeli);
						gotoxy(16,11);bg_whiteblack();printf("Tanggal		: %.2d-%.2d-%.4d", Parent->struk.waktu.tanggal, Parent->struk.waktu.bulan, Parent->struk.waktu.tahun);
						gotoxy(16,12);bg_whiteblack();printf("Jam		: %.2d:%.2d:%.2d", Parent->struk.waktu.jam, Parent->struk.waktu.menit, Parent->struk.waktu.detik);
						gotoxy(16,13);bg_whiteblack();printf("Status		: %s", Parent->struk.status);
						gotoxy(16,14);bg_whiteblack();printf("---------------------------------------\n");
						
						printParent(L, noMeja);
						reset();
					}
				break;
				case 51 : //buat pesanan
					kertasMenu(makan, minum);
					gotoxy(13,4);bg_whiteblack();printf("        * LA GRANDE *     \n");reset();
					gotoxy(18,6);bg_whitejingga();printf("ITALIAN RESTAURANT");reset();
					gotoxy(18,7);bg_whiteblack();printf("------------------\n");
					printMenu(makan, minum);
					reset();
					gotoxy(52,6);printf("Masukkan Nama Pembeli : ");fflush(stdin);gets(namaPembeli);
					i=8; j=9;
					while(strlen(namaPembeli)==0){
						gotoxy(57,i++);printf("[!] Nama Tidak Boleh Kosong [!]");j++;
						gotoxy(52,j++);printf("Masukkan Nama Pembeli : ");fflush(stdin);gets(namaPembeli);
						i++;
						j++;
					}
					insertLastParent(&L, makeParent(L, namaPembeli, noStruk++));
					Parent = findParent(L, noStruk-1);
					gotoxy(52,j++);printf("Nomor Meja : %d", Parent->struk.noMeja);
					do{
						j++;
						gotoxy(55,j++);printf("Masukkan Nama Menu : ");fflush(stdin);gets(namaMenu);j++;
						if(cekNamaMenu(makan, namaMenu)==true || cekNamaMenu(minum, namaMenu)==true){
							gotoxy(55,j++);printf("Masukkan Jumlah Menu %s : ", namaMenu);scanf("%d", &jumlah);
							while(jumlah<1){
								j++;
								gotoxy(60,j++);printf("[!] Jumlah Invalid [!]\n");
								j++;
								gotoxy(55,j++);printf("Masukkan Jumlah Menu %s : ", namaMenu);scanf("%d", &jumlah);
								j++;
							}
							if(findMenuInParent(Parent, namaMenu)==true){
								addJml(&L, Parent->struk.noMeja, namaMenu, jumlah);
							}else{
								insertLastChild(L, Parent->struk.noStruk, makePesanan(namaMenu, jumlah, makan, minum));
							}
							
							add = findInTerlaris(terlaris, namaMenu, jumlah, batas);
							if(add != -1){ // jika sudah ada dalam array
								terlaris[add].jumlah += jumlah;
							} else { // merupakan menu baru 
								terlaris[batas] = makeTerlaris(makan, minum, namaMenu, jumlah);
								batas++;
							}
							
						}else if(strcmpi(namaMenu, "-")==0){
							gotoxy(60,j++);printf("[~] Pesanan Berhasil Dibuat [~]");
						}else{
							gotoxy(60,j++);printf("[!] Menu Invalid [!]\n");
						}
					}while(strcmpi(namaMenu, "-")!=0);
				break;
				case 52 : //add menu ke bill tertentu - feb
					
					if(isEmpty(L)){
						printf("\n\t\t[!] Belum Ada Struk Aktif [!]");
						break;
					}
					tampilNoMeja(L);
					reset();
					kertasMenu(makan, minum);
					gotoxy(13,4);bg_whiteblack();printf("        * LA GRANDE *     \n");reset();
					gotoxy(18,6);bg_whitejingga();printf("ITALIAN RESTAURANT");reset();
					gotoxy(18,7);bg_whiteblack();printf("------------------\n");
					printMenu(makan, minum);
					reset();
					
					gotoxy(3,1);printf("Masukkan Nomor Meja yang ingin Ditambahkan Pesanannya : ");scanf("%d", &noMeja);
					Parent = findParentByMeja(L, noMeja);
					if(Parent == NULL){
						gotoxy(8,2);printf("[!] Nomor Meja Tidak Ditemukan [!]");
					}else if(strcmpi(Parent->struk.status, "Lunas")==0){
						gotoxy(8,2);printf("[!] Pesanan Sudah Lunas [!]");
					}else{
						y = 6;
						do{
							gotoxy(60, y++);printf("Masukkan Nama Menu : ");fflush(stdin);gets(namaMenu); y++;
							if(cekNamaMenu(makan, namaMenu)==false && cekNamaMenu(minum, namaMenu)==false){
								gotoxy(65, y++);printf("[!] Nama Menu Invalid [!]"); y++;
							}
						}while(cekNamaMenu(makan, namaMenu)==false && cekNamaMenu(minum, namaMenu)==false);
						do{
							gotoxy(60, y++);printf("Masukkan Jumlah : ");scanf("%d", &jumlah);y++;
							if(jumlah<1){
								gotoxy(65, y++);printf("[!] Jumlah Menu Invalid [!]");y++;
							}
						}while(jumlah<1);
						if(findMenuInParent(Parent, namaMenu)==true){
							addJml(&L, Parent->struk.noMeja, namaMenu, jumlah);
						}else{
							insertLastChild(L, Parent->struk.noStruk, makePesanan(namaMenu, jumlah, makan, minum));
						}
						gotoxy(65, y++);printf("[+] Berhasil Menambahkan %s sejumlah %d [+]", namaMenu, jumlah);
						add = findInTerlaris(terlaris, namaMenu, jumlah, batas);
						if(add != -1){ // jika sudah ada dalam array
							terlaris[add].jumlah += jumlah;
						} else { // merupakan menu baru 
							terlaris[batas] = makeTerlaris(makan, minum, namaMenu, jumlah);
							batas++;
						}
					}
				break;
			case 53 : //split bill
				if(isEmpty(L)){
					printf("\n\t\t[!] Belum Ada Struk Aktif [!]");
					break;
				}
				tampilNoMeja(L);
				reset();
				y=6;
				gotoxy(70,y++);printf("Masukkan Nomor Meja : ");scanf("%d", &noMeja);y++;
				
				find = findParentByMeja(L, noMeja); // struk asal
				if(find == NULL){
					gotoxy(75,y++);printf("[!] Nomor Meja Tidak Ditemukan [!]");y++;
				}else if(strcmpi(find->struk.status, "Lunas")==0){
					gotoxy(75,y++);printf("[!] Pesanan Sudah Lunas [!]");y++;
				}else{
					kertasPesanan(L, noMeja);
					gotoxy(23,4);bg_whiteblack();printf("       * LA GRANDE *     \n");reset();
					gotoxy(28,6);bg_whitejingga();printf("ITALIAN RESTAURANT");reset();
					gotoxy(29,8);bg_whiteblack();printf("Nomor Struk : %d", Parent->struk.noStruk);
					gotoxy(16,9);bg_whiteblack();printf("---------------------------------------\n");
					gotoxy(16,10);bg_whiteblack();printf("Nama Pembeli	: %s", Parent->struk.namaPembeli);
					gotoxy(16,11);bg_whiteblack();printf("Tanggal		: %.2d-%.2d-%.4d", Parent->struk.waktu.tanggal, Parent->struk.waktu.bulan, Parent->struk.waktu.tahun);
					gotoxy(16,12);bg_whiteblack();printf("Jam		: %.2d:%.2d:%.2d", Parent->struk.waktu.jam, Parent->struk.waktu.menit, Parent->struk.waktu.detik);
					gotoxy(16,13);bg_whiteblack();printf("Status		: %s", Parent->struk.status);
					gotoxy(16,14);bg_whiteblack();printf("---------------------------------------\n");
					
					printParent(L, noMeja);
					reset();
					
					while(1){
						
						gotoxy(70,y++);printf("Masukkan jumlah split bill : ");scanf("%d", &split);y++;
						if(split < 2){
							gotoxy(75,y++);printf("[!] Jumlah split bill harus lebih dari 1 [!]");y++;
						} else break;
					}
					i = 1;
					while(i < split){ // sisa jadi struk itu sendiri
						gotoxy(70,y++);printf("Struk ke-%d", i);y++;
						gotoxy(70,y++);printf("==========================");y++;
						gotoxy(70,y++);printf("Masukkan Nama Pembeli : ");fflush(stdin);gets(namaPembeli);y++;
						while(strlen(namaPembeli)==0){
							gotoxy(75,y++);printf("[!] Nama Tidak Boleh Kosong [!]");y++;
							gotoxy(70,y++);printf("Masukkan Nama Pembeli : ");fflush(stdin);gets(namaPembeli);y++;
						}
						insertLastParent(&L, makeParent(L, namaPembeli, noStruk++));
						Parent = findParent(L, noStruk-1); // struk tujuan
						gotoxy(70,y++);printf("Nomor Meja : %d", Parent->struk.noMeja);y++;
						do{
							gotoxy(70,y++);printf("Masukkan Nama Menu : ");fflush(stdin);gets(namaMenu);y++;

							matchMenu = findMenu(find->firstChild, namaMenu);
							if(matchMenu != NULL){ // nama menu ditemukan
								gotoxy(70,y++);printf("Masukkan Jumlah Menu %s : ", namaMenu);scanf("%d", &jumlah);y++;
								while(jumlah > matchMenu->pesanan.jmlPesanan){ // jika jumlah lebih dari yang sudah dipesan
									gotoxy(75,y++);printf("[!] Jumlah Invalid [!]");y++;
									gotoxy(70,y++);printf("Masukkan Jumlah Menu %s : ", namaMenu);scanf("%d", &jumlah);y++;
								}
								if(findMenuInParent(Parent, namaMenu)==true){ // memasukkan ke struk baru
									addJml(&L, Parent->struk.noMeja, namaMenu, jumlah);
								}else{
									insertLastChild(L, Parent->struk.noStruk, makePesanan(namaMenu, jumlah, makan, minum));
								}
								
								if(jumlah < matchMenu->pesanan.jmlPesanan){ // mengurangi menu dari struk asal
									matchMenu->pesanan.jmlPesanan -= jumlah;
								} else {
									deleteAtChild(L, find->struk.noStruk, namaMenu); // menghapus menu dari struk asal
								}
							}else{
								if(strcmpi(namaMenu, "-") == 0){
									gotoxy(75,y++);printf("[] Pesanan Berhasil Dibuat []");y++;
								} else {
									gotoxy(75,y++);printf("[!] Menu Invalid [!]");y++;
								}
							}
						}while(strcmpi(namaMenu, "-")!=0);
						i++;
					}
					gotoxy(75,y++);printf("[!] Berhasil Memisahkan Struk menjadi %d", split);y++; 
				}
				break;
				case 54 : //merge bill
					if(isEmpty(L)){
						printf("\n\n\t\t[!] Belum Ada Struk Aktif [!]");
						break;
					}
					if(is2Parent(L)==false){
						printf("\n\n\t\t[!] Hanya Ada 1 Struk, Tidak Dapat Menggabungkan Struk [!]");
						break;
					}
					tampilNoMeja(L);
					reset();
					i = 0;
					terkecil = 0;
					printf("\n\tMasukkan nomor meja yang ingin digabung: ");
					while(1){
						printf("\n\tNomor meja ke-%d : ", i+1);scanf("%d", &nomor[i]);
						search2 = findParentByMeja(L, nomor[i]); // mencari struk dari nomor meja
						if(nomor[i] <= 0){ // untuk keluar dari input
							if(i < 2){ // jika nomor meja yang dimasukkan, jumlahnya baru 1 atau 0
								printf("\n\t\t[!] Jumlah struk yang ingin digabung minimal 2 [!]\n");
							} else {
								mergeBill(&L, makan, minum, nomor, i); // index terakhir
								printf("\n\t\t[+] Berhasil menggabungkan struk [+]");
								break;
							}
						} else if(search2 == NULL){
							printf("\n\t\t[!] Nomor meja %d tidak ditemukan [!]", nomor[i]);
							printf("\n\t\t    Batal menggabungkan struk...");
							break;
						} else if(strcmpi(search2->struk.status, "Lunas")==0) {
							printf("\n\t\t[!] Pesanan Sudah Lunas [!]");
						} else if(!isNewStruk(nomor, i, nomor[i])) { // tidak boleh sama dengan struk sebelumnya
							printf("\n\t[!] Tidak dapat menggabungkan struk yang sama [!]\n");
						} else {
							terkecil = (terkecil < nomor[i])? terkecil : nomor[i];
							i++; // menyimpan data struk yang ingin digabung
						}
					}
				break;
				case 55 : // bayar
					if(isEmpty(L)){
						printf("\n\t\t[!] Belum Ada Struk Aktif [!]");
						break;
					}
					
						tampilNoMeja(L);
						reset();
					gotoxy(3, 2);printf("Masukkan Nomor Meja : ");scanf("%d", &noMeja);
					Parent = findParentByMeja(L, noMeja);
					if(Parent == NULL){
						printf("\n\t\t[!] Nomor Meja Tidak Ditemukan [!]");
					}else if(strcmpi(Parent->struk.status, "belum lunas")==0){
					
						kertasPesanan(L, noMeja);
						gotoxy(23,4);bg_whiteblack();printf("       * LA GRANDE *     \n");reset();
						gotoxy(28,6);bg_whitejingga();printf("ITALIAN RESTAURANT");reset();
						gotoxy(29,8);bg_whiteblack();printf("Nomor Struk : %d", Parent->struk.noStruk);
						gotoxy(16,9);bg_whiteblack();printf("---------------------------------------\n");
						gotoxy(16,10);bg_whiteblack();printf("Nama Pembeli	: %s", Parent->struk.namaPembeli);
						gotoxy(16,11);bg_whiteblack();printf("Tanggal		: %.2d-%.2d-%.4d", Parent->struk.waktu.tanggal, Parent->struk.waktu.bulan, Parent->struk.waktu.tahun);
						gotoxy(16,12);bg_whiteblack();printf("Jam		: %.2d:%.2d:%.2d", Parent->struk.waktu.jam, Parent->struk.waktu.menit, Parent->struk.waktu.detik);
						gotoxy(16,13);bg_whiteblack();printf("Status		: %s", Parent->struk.status);
						gotoxy(16,14);bg_whiteblack();printf("---------------------------------------\n");
						
						printParent(L, noMeja);
						reset();
						y = 6;
						total = totalPesanan(Parent, makan, minum); 
						gotoxy(70,y++);printf("Total Harga Pesanan : Rp %.2f", total);y++;
						gotoxy(70,y++);printf("Masukkan jumlah uang : ");scanf("%f", &uang);y++;
						while(uang < totalPesanan(Parent, makan, minum)){
							y++;
							gotoxy(75,y++);printf("[!] Uang Tidak Cukup [!]"); y++;
							gotoxy(70,y++);printf("Masukkan jumlah uang : ");scanf("%f", &uang);y++;
						}
						if(uang - totalPesanan(Parent, makan, minum) == 0){
							gotoxy(75,y++);printf("[] Berhasil Membayar []");y++;
						}else{
							gotoxy(75,y++);printf("[] Berhasil Membayar []");y++;
							gotoxy(75,y++);printf("[+] Kembalian : Rp %.2f", uang - totalPesanan(Parent, makan, minum));y++;
						}
						strcpy(Parent->struk.status, "Lunas");
						insertLastParent(&riwayat, Parent->struk);
						parent2 = findParentByMeja(riwayat, Parent->struk.noStruk);
						tempChild = Parent->firstChild;
						while(tempChild!=NULL){
							insertLastChild(riwayat, Parent->struk.noStruk, makePesanan(tempChild->pesanan.namaPesanan, tempChild->pesanan.jmlPesanan, makan, minum));
							tempChild = tempChild->next;
						}
					}else{
						kertasPesanan(L, noMeja);
						gotoxy(23,4);bg_whiteblack();printf("       * LA GRANDE *     \n");reset();
						gotoxy(27,6);bg_whitejingga();printf("ITALIAN RESTAURANT");reset();
						gotoxy(29,8);bg_whiteblack();printf("Nomor Struk : %d", Parent->struk.noStruk);
						gotoxy(16,9);bg_whiteblack();printf("---------------------------------------\n");
						gotoxy(16,10);bg_whiteblack();printf("Nama Pembeli	: %s", Parent->struk.namaPembeli);
						gotoxy(16,11);bg_whiteblack();printf("Tanggal		: %.2d-%.2d-%.4d", Parent->struk.waktu.tanggal, Parent->struk.waktu.bulan, Parent->struk.waktu.tahun);
						gotoxy(16,12);bg_whiteblack();printf("Jam		: %.2d:%.2d:%.2d", Parent->struk.waktu.jam, Parent->struk.waktu.menit, Parent->struk.waktu.detik);
						gotoxy(16,13);bg_whiteblack();printf("Status		: %s", Parent->struk.status);
						gotoxy(16,14);bg_whiteblack();printf("---------------------------------------\n");
						
						printParent(L, noMeja);
						reset();
						y = 6;
						total = totalPesanan(Parent, makan, minum); 
						gotoxy(75,y++);printf("Pesanan Sudah Lunas dengan Total Harga Rp %.2f", total);
					}
				break;
				case 56 : //laporan, omzet + best selling makan minum
					if(!isEmpty(riwayat)){
						printf("\n\t\t\t\tLa Grande\n");
						printf("------------------------------------------------------------------------------------\n");
						printf("\t\t\t	Laporan Omzet\n");
						printf("------------------------------------------------------------------------------------\n");
						printf("\t\t\tPer Tanggal	: %.2d-%.2d-%.4d												\n", Parent->struk.waktu.tanggal, Parent->struk.waktu.bulan, Parent->struk.waktu.tahun);
					    printf("====================================================================================\n");
					    printf("No. Struk | No. Meja | Nama Pembeli     | Sub Total    | Modal       | Keuntungan   \n");
					    printf("====================================================================================\n");
						printRiwayat(riwayat, makan, minum);
					    printf("====================================================================================\n");
					    printf("Total                        		| %-12.2f | %-11.2f | %-13.2f\n",
					           totalDipesan(riwayat, makan, minum), totalModal(riwayat, makan, minum), totalDipesan(riwayat, makan, minum) - totalModal(riwayat, makan, minum));	
						printf("------------------------------------------------------------------------------------\n");
						
						if(hitTerbanyak(makan, terlaris, batas)>0){
							printf("\n\tMakan Terlaris adalah : ");tampilTerbanyak(makan, terlaris, batas);
						}
						
						if(hitTerbanyak(minum, terlaris, batas)>0){
							printf("\n\tMinum Terbanyak adalah : ");tampilTerbanyak(minum, terlaris, batas);	
						}
					}else{
						printf("\n\n\t[!] Belum Ada Penjualan [!]"); 
					}
				break;
			}getch();	system("cls");
        	}else if(ch == 27){
        		printf("\n\n"); 
                break;
			}
		
		}while(menu!=27); //ESC
	return 0;
}
