#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMP 100

struct employee{
	int id;
	char name[60];
	char nationalid[25];
	char dept[25];
	char title[25];
	char type[25];
	char joindate[25];
	char bank[25];
	double salary;
	double transport;
	double medical;
	char status[20];
};

struct attendance{
	int empid;
	char month[10];
	int worked;
	int absent;
	double overtime;
};

struct payroll{

int empid;
char month[20];
double gross;
double tax;
double rssb;
double absentded;
double loan;
double totalded;
double net;

};

//button id

#define BTN_ADD 101
#define BTN_ATT 102
#define BTN_ALLOW 103
#define BTN_CSLC 104
#define BTN_SLIP 105
#define BTN_UPDATE 106
#define BTN_TERM 107
#define BTN_REPORT 108

//WHERE WE STORE DATA

struct employee emp[100];
int empcount=0;

struct attendance att[500];
int attcount=0;

struct payroll pay[500];
int paycount=0;
 //handle of box edit
 
 HWND hnid,hname, hdept, htitle, htype, hdate, hbank,hsal, hstatus;
 HWND hmonth, hworkrd, habsent, hot, htrasn, hmed, hbonus, hloan;
 HWND hlistemp, hlistatt;
 
 //function used to store and read
 
 void savedata(){
 	FILE *f=fopen("employee.dat", "wb");  //wb writte binary
 	if( f!= NULL){
	 
 	fwrite(&empcount,sizeof(int),1, f);
 	fwrite(emp,sizeof(struct employee), empcount,f);
 	fclose(f);
 }
 f= fopen("attendance.dat", "wb");
 if(f != NULL){
 	fwrite (&attcount,sizeof(int),1,f);
 	fwrite(att, sizeof(struct attendance),attcount,f);
 	fclose(f);	
 }
 f= fopen("payroll.dat", "wb");
 if(f != NULL){
 	fwrite(&paycount,sizeof(int),1 ,f);
 	fwrite(pay, sizeof(struct payroll),paycount,f);
 	fclose(f);
 }
	 }
	 //where we find employe based on id
	 int findemp(int id){
	 	int i;
	 	for( i =0; i< empcount; i++){
	 		if(emp[i].id==id) return i;
	 		
		 }
	 	return -1;
	 }
 //count tax based on groee salary
 
 double caltax(double gross){
 	if(gross<=60000.0) return 0.0;
 	if(gross<100000.0) return (gross-60000.0) * 0.20;
 	return( 40000.0*0.20) +((gross-100000.0) * 0.30);
 }
 
 //refresh list ofemp whose atend job
 
 void refreshtables(){
 	int i;
 	char line[200];
 	SendMessage(hlistemp, LB_RESETCONTENT,0,0);
 	
 	for(i =0; i< empcount; i++ ){
 		sprintf(line, "ID:%d | %s | %s | %s % Sal:%.0f | %s",
 		emp[i].id, emp[i].name, emp[i].dept, emp[i].type, emp[i].salary, emp[i].status);
 		SendMessage(hlistemp,LB_ADDSTRING, 0, (LPARAM)line);
 		
	 }
 	SendMessage(hlistatt, LB_RESETCONTENT, 0, 0);
 	for (i = 0; i <attcount; i++){
 		sprintf(line, "ID:%d | %s | W:%d | A:%d | OT:%.1f",
                att[i].empid, att[i].month, att[i].worked,
                att[i].absent, att[i].overtime);
                SendMessage(hlistatt, LB_ADDSTRING, 0, (LPARAM)line);
 		
 		
	 }
 	
 }
 //function used to receiver new enp adn dave them into array
 
 void addemployee(HWND hwnd){
 	char bid[20], bsal[20];
 	struct employee e;
 	GetWindowText(hnid,bid,20);
 	GetWindowText(hsal,bsal,20);
 	e.id =atoi(bid);
 	e.salary=atof(bsal);
 	if(e.id<=0 || findemp(e.id) != -1){
 	MessageBox(hwnd,"imvalid or duplicate employee id!" ,"error", MB_OK);
 		return;
	 }
	 if(e.salary<=0){
	 	MessageBox(hwnd, "Salary must be greater than 0!", "Error", MB_OK);
	 	return;
	 }
GetWindowText(hname, e.name, 60);
 GetWindowText(hnid, e.nationalid, 25);
 GetWindowText(hdept, e.dept, 25);
 GetWindowText(htitle, e.title, 30);
 GetWindowText(htype, e.type, 20);
 GetWindowText(hdate, e.joindate, 15);
 GetWindowText(hbank, e.bank, 25);
 GetWindowText(hstatus, e.status, 20);
 	
 if (strlen(e.name) ==0 || strlen (e.nationalid) ==0){
 	MessageBox(hwnd, "Name and National ID are required!", "Error", MB_OK);
 	return;
 }
 
}
 

int main(){
	
	return 0;
}
