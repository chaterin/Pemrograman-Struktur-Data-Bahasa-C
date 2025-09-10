#include "header.h"
void createEmpty(ListParent *L){
	L->firstParent = NULL;
}
bool isEmpty(ListParent L){
	return L.firstParent == NULL;
}
bool haveChild(adrParent ap){
	return ap->firstChild != NULL;
}
adrParent alokasiParent(Struk data){
	adrParent ap;
	ap = (adrParent) malloc(sizeof(Parent));
	ap->next = NULL;
	ap->firstChild = NULL;
	ap->struk = data;
	return ap;
}
adrParent findParentByMeja(ListParent L, int noMeja){
	adrParent temp = NULL;
	temp = L.firstParent;

	while(temp!=NULL){
		if(temp->struk.noMeja == noMeja){
			return temp;
		}
		temp = temp->next;
	}
	return NULL;
	
}
Struk makeParent(ListParent L, string namaPembeli, int noStruk){
	Struk temp;
	strcpy(temp.namaPembeli, namaPembeli);
	strcpy(temp.status, "Belum Lunas");
	temp.noStruk = noStruk;
	temp.waktu = systemDate(); 
	do{
		temp.noMeja = rand()%(100-1+1)+1;
	}while(findParentByMeja(L, temp.noMeja)!=NULL);
	return temp;
}
adrParent findParent(ListParent L, int noStruk){
	adrParent temp = NULL;
	temp = L.firstParent;
	while(temp!=NULL){
		while(temp!=NULL){
			if(temp->struk.noStruk == noStruk){
				return temp;
			}
			temp = temp->next;
		}
		return NULL;
	}
}
void insertFirstParent(ListParent *L, Struk data){
	adrParent temp = alokasiParent(data);
	temp->next = L->firstParent;
	L->firstParent = temp;
}
void insertLastParent(ListParent *L, Struk data){
	adrParent dataBaru = alokasiParent(data);
	if(isEmpty(*L)){
		insertFirstParent(&(*L), data);
	}else{
		adrParent temp = L->firstParent;
		while(temp->next != NULL){
			temp = temp->next;
		}
		temp->next = dataBaru;
	}
}
void deleteFirstParent(ListParent *L){
	adrParent temp = L->firstParent;
	if(!isEmpty(*L)){
		deleteAllChild(temp);
		L->firstParent = L->firstParent->next;
		free(temp);
	}
}
void deleteAtParent(ListParent *L, int noStruk){
	adrParent temp = L->firstParent;
	adrParent hapus;
	if(!isEmpty(*L)){
		if(temp->struk.noStruk == noStruk){
			deleteFirstParent(&(*L));
		}else{
			while(temp->next != NULL){
				if(temp->next->struk.noStruk == noStruk){
					hapus = temp->next;
					temp->next = temp->next->next;
					
					deleteAllChild(hapus);
					free(hapus);
					hapus = NULL;
					break;
				}
				temp = temp->next;
			}
		}
	}
}
void deleteAllChild(adrParent parent){
	adrChild temp;
	while(haveChild(parent)){
		temp = parent->firstChild;
		parent->firstChild = parent->firstChild->next;
		free(temp);
	}
}
void printParent(ListParent L, int nomorMeja){
	adrChild C;
	adrParent P = findParentByMeja(L, nomorMeja);
	int y=16;
	if(P!=NULL){
		if(P->firstChild!=NULL){
			C = P->firstChild;
			while(C!=NULL){
				gotoxy(16,y);bg_whiteblack();printf("* %s", C->pesanan.namaPesanan);
				gotoxy(39,y);bg_whiteblack();printf("%d", C->pesanan.jmlPesanan);
				gotoxy(43,y);bg_whiteblack();printf("Rp %.2f\n", C->pesanan.hargaJual * C->pesanan.jmlPesanan);
				C = C->next;
				y+=2;
			}
			gotoxy(16,y);bg_whiteblack();printf("------------------' '------------------");reset();
		}
	}
}
bool is2Parent(ListParent L){
	adrParent temp = L.firstParent;
	int count=0;
	while(temp!=NULL){
		if(strcmpi(temp->struk.status, "belum lunas")==0){
			count++;
		}
		temp = temp->next;
	}
	if(count<2){
		return false;
	}else{
		return true;
	}
}
bool findMenuInParent(adrParent Parent, string namaMenu){
	adrChild temp = Parent->firstChild;
	while(temp!=NULL){
		if(strcmpi(temp->pesanan.namaPesanan, namaMenu)==0){
			return true;
		}
		temp = temp->next;
	}
	return false;
}
void addJml(ListParent *L, int noMeja, string namaMenu, int jumlah){
	adrChild temp = findParentByMeja((*L), noMeja)->firstChild;
	
	while(temp!=NULL){
		if(strcmpi(temp->pesanan.namaPesanan, namaMenu)==0){
			temp->pesanan.jmlPesanan += jumlah;
		}
		temp = temp->next;
	}
}
void printRiwayat(ListParent riwayat, ListMenu makan, ListMenu minum){
	adrParent temp = riwayat.firstParent;
	while(temp!=NULL){
		float total = totalPesanan(temp, makan, minum);
		float modal = modalParent(temp, makan, minum);
		printf("%-9d | %-8d | %-16s | %-12.2f | %-11.2f | %-13.2f\n",
               temp->struk.noStruk,
               temp->struk.noMeja,
               temp->struk.namaPembeli,
               total,
               modal,
               total-modal);
		temp = temp->next;
	}
}
