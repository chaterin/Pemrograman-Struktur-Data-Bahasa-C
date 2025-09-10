#include "header.h"
Pesanan makePesanan(string namaPesanan, int jmlPesanan, ListMenu makan, ListMenu minum){
	adrMenu menu; 
	menu = cekNamaMenu(makan, namaPesanan)?findMenu1(makan, namaPesanan):findMenu1(minum, namaPesanan); 
	Pesanan data;
	strcpy(data.namaPesanan, namaPesanan);
	data.jmlPesanan = jmlPesanan;
	data.hargaJual = menu->harga; 
	//harga, modal buat fungsi baru buat cari sesuai namapesan gasi
	return data;
}
adrChild alokasiChild(Pesanan data){
  adrChild ac;
	ac = (adrChild) malloc(sizeof(Pesanan));
	ac->next = NULL;
	ac->pesanan = data;
	return ac;
}
void insertFirstChild(ListParent L, int noStruk, Pesanan data){
  adrParent parent = findParent(L, noStruk);
	if(parent != NULL){
		adrChild dataBaru = alokasiChild(data);
		dataBaru->next = parent->firstChild;
		parent->firstChild = dataBaru;
	}
}
void insertLastChild(ListParent L, int noStruk, Pesanan data){
	adrParent parent = findParent(L, noStruk);
	if(parent != NULL){ //parent ketemu, ada isinya
		adrChild dataBaru = alokasiChild(data);
		if(parent->firstChild==NULL){ //anak pertama
			parent->firstChild = dataBaru;
		}else{
			adrChild temp = parent->firstChild;
			while(temp->next != NULL){
				temp = temp->next;
			}
			temp->next = dataBaru;
		}
	}
}
void deleteFirstChild(ListParent L, int noStruk){
  adrParent parent = findParent(L, noStruk);
	if(parent != NULL){
		if(haveChild(parent)){
			adrChild temp = parent->firstChild;
			parent->firstChild = parent->firstChild->next;
			free(temp);
		}
	}
}
void deleteAtChild(ListParent L, int noStruk, string namaPesanan) {
    adrParent parent = findParent(L, noStruk);
    if (parent != NULL) {
        if (haveChild(parent)) {
            adrChild temp = parent->firstChild;
            adrChild prev = NULL;
            if (strcmpi(temp->pesanan.namaPesanan, namaPesanan) == 0) {
                parent->firstChild = temp->next;
                free(temp);
                return;
            }
            while (temp != NULL && temp->next != NULL) {
                if (strcmpi(temp->next->pesanan.namaPesanan, namaPesanan) == 0) {
                    adrChild hapus = temp->next;
                    temp->next = hapus->next;
                    free(hapus);
                    return;
                }
                temp = temp->next;
            }
		}
	}
}
