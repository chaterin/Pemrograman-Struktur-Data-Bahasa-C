#include "header.h"
void gotoxy(int x, int y){
	COORD coord;
	coord.X = x;
	coord.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
void hide_cur(){
	HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO info;
	info.dwSize = 100;
	info.bVisible = FALSE;
	SetConsoleCursorInfo(consoleHandle, &info);
}
void red(){
	printf("\033[0;31m");
}
void kuning(){
	printf("\033[0;33m");
}
void biru(){
	printf("\033[0;34m");
}
void ungu(){
	printf("\033[0;35m");
}
void green(){
	printf("\033[0;32m");
}
void reset(){
	printf("\033[0;0m");
}
void jingga() { //cyan 36
    printf("\033[0;33m");
}
void white() {
    printf("\033[0;37m");
}
void dark_red(){
	printf("\033[2;31m");
}
void bold() {
    printf("\033[1m");
}
void bg_red() {
    printf("\033[41m");
}
void bg_purple(){
	printf("\033[45m");
}
void bright_green() {
    printf("\033[1;32m");
}
void bright_purple(){
	printf("\033[1;35m");
}
void underline() {
    printf("\033[4m");
}
void invert() {
    printf("\033[7m");
}
void dim() {
    printf("\033[2m");
}
void magenta(){
	printf("\033[0;35m");
}
void bg_white(){
	printf("\033[47m");
}
void black_white(){
	printf("\033[47;30m");
}
void bright_white(){
	printf("\033[97m");
}
void bg_whiteblack(){
	printf("\033[107;30m");
}
void bg_whitejingga(){
	printf("\033[107;33m");
}
void brown() {
    printf("\033[38;5;94m"); 
}
void brownWhite(){
	 printf("\033[38;5;15;48;5;94m"); 
}
void drawBorder(int x, int y){ 
	int i, j;
	char horizon, vert, pojokIA, pojokAA, pojokIB, pojokAB;
	horizon = 205;
	vert = 186;
	pojokIA = 201;
	pojokAA = 187;
	pojokIB = 200;
	pojokAB = 188;
	gotoxy(45,0);
	printf("%c", pojokIA);
	for(i=0;i<x-2;i++){ //atas
		gotoxy(45+i+1, 0);
		printf("%c", horizon);
	}
	gotoxy(45+x-1, 0);
	printf("%c", pojokAA);
	for(i=0;i<x;i++){ //bawah
		gotoxy(45+i, y-1);
		printf("%c", horizon);
	}
	gotoxy(45,y-1);
	printf("%c", pojokIB);
	for(i=1;i<y-1;i++){ //kiri
		gotoxy(45+0, i);
		printf("%c", vert);
	}
	for(i=0;i<y-2;i++){ //kanan
		gotoxy(45+x-1, i+1);
		printf("%c", vert);
	}
	gotoxy(45+x-1,y-1);
	printf("%c", pojokAB);
}
void printLoginPage(){
	int i;
	gotoxy(58, 4); printf("La Grande");
	green(); gotoxy(51, 25); printf("%c%c%c%c%c%c%c%c", 205, 205, 205, 205, 205, 205, 205, 205); //kalo mau perulangan buatin ya wkwk
	reset(); gotoxy(59, 25); printf("%c%c%c%c%c%c%c%c", 205, 205, 205, 205, 205, 205, 205, 205);
	red(); gotoxy(67, 25);   printf("%c%c%c%c%c%c%c", 205, 205, 205, 205, 205, 205, 205);
    green(); gotoxy(51, 26); printf("Authenti");
	reset(); gotoxy(59, 26); printf("c Italia");
	red(); gotoxy(67, 26);   printf("n Taste");
    green(); gotoxy(51, 27); printf("%c%c%c%c%c%c%c%c", 205, 205, 205, 205, 205, 205, 205, 205);
	reset(); gotoxy(59, 27); printf("%c%c%c%c%c%c%c%c", 205, 205, 205, 205, 205, 205, 205, 205);
	red(); gotoxy(67, 27);   printf("%c%c%c%c%c%c%c", 205, 205, 205, 205, 205, 205, 205);
	reset();
}
void printKotakUsnPass(int x, int y, int gotoY){
	int i, j;
	char horizon, vert, pojokIA, pojokAA, pojokIB, pojokAB;
	horizon = 196;
	vert = 179;
	pojokIA = 218;
	pojokAA = 191;
	pojokIB = 192;
	pojokAB = 217;
	gotoxy(50,gotoY);
	printf("%c", pojokIA);
	for(i=0;i<x-2;i++){ //atas
		gotoxy(50+i+1, gotoY);
		printf("%c", horizon);
	}
	gotoxy(50+x-1, gotoY);
	printf("%c", pojokAA);
	for(i=0;i<x;i++){ //bawah
		gotoxy(50+i, gotoY+y-1);
		printf("%c", horizon);
	}
	gotoxy(50,gotoY+y-1);
	printf("%c", pojokIB);
	for(i=1;i<y-1;i++){ //kiri
		gotoxy(50+0, gotoY+i);
		printf("%c", vert);
	}
	for(i=0;i<y-2;i++){ //kanan
		gotoxy(50+x-1, gotoY+i+1);
		printf("%c", vert);
	}
	gotoxy(50+x-1,gotoY+y-1);
	printf("%c", pojokAB);
}
void printKotakLogin(int x, int y, int gotoY){
	int i, j;
	char horizon, vert, pojokIA, pojokAA, pojokIB, pojokAB;
	horizon = 205;
	vert = 186;
	pojokIA = 201;
	pojokAA = 187;
	pojokIB = 200;
	pojokAB = 188;
	gotoxy(50,gotoY); printf("%c", pojokIA);
	for(i=0;i<x-2;i++){ //atas
		gotoxy(50+i+1, gotoY);
		printf("%c", horizon);
	}
	gotoxy(50+x-1, gotoY);
	printf("%c", pojokAA);
	for(i=0;i<x;i++){ //bawah
		gotoxy(50+i, gotoY+y-1);
		printf("%c", horizon);
	}
	gotoxy(50,gotoY+y-1);
	printf("%c", pojokIB);
	for(i=1;i<y-1;i++){ //kiri
		gotoxy(50+0, gotoY+i);
		printf("%c", vert);
	}
	for(i=0;i<y-2;i++){ //kanan
		gotoxy(50+x-1, gotoY+i+1);
		printf("%c", vert);
	}
	gotoxy(50+x-1,gotoY+y-1);
	printf("%c", pojokAB);
}
Waktu systemDate(){
	Waktu temp;
	time_t t;
    struct tm *local_time;
    t = time(NULL);
    local_time = localtime(&t);
    temp.tanggal = local_time->tm_mday;
    temp.bulan = local_time->tm_mon + 1;
    temp.tahun = local_time->tm_year + 1900;
	temp.jam = local_time->tm_hour;
    temp.menit = local_time->tm_min;
    temp.detik = local_time->tm_sec;
    
    return temp;
}
void color(int warna){
	SetConsoleTextAttribute (GetStdHandle (STD_OUTPUT_HANDLE),warna);	
}
void tampilNoMeja(ListParent L){
	adrParent bantu = L.firstParent; 
	int count = 1; 
	int x = 70, y=2; 
	gotoxy(69,1);printf("Nomor Meja Restaurant : "); 
	while(bantu!=NULL){
		
		if(strcmpi(bantu->struk.status, "Lunas") == 0){
			color(928);
		}else{
			color(847); 
		}
		
		gotoxy(x,y);printf("[%d]", bantu->struk.noMeja);
		
		x+=9; 
		if(count%3==0){
			y+=2;
			x=70;  		
		}
		count++; 
		bantu = bantu->next; 
	}
}
