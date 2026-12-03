#ifndef PAYROLL_H
#define PAYROLL_H

#define _WIN32_IE 0x0500
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EMP  100
#define MAX_ATT  500
#define MAX_PAY  500
#define MAX_HIST 1000
#define MIN_WAGE 100000.0

/* --- STRUCTURES --- */
struct employee {
    int id;
    char name[60];
    char nationalid[25];
    char dept[25];
    char title[30];
    char type[25];
    char joindate[20];
    char bank[25];
    double salary;
    double transport;
    double medical;
    char status[20];
};

struct attendance {
    int empid;
    char month[15];
    int worked;
    int absent;
    double overtime;
};

struct payroll {
    int empid;
    char month[15];
    double basic;
    double housing;
    double transport;
    double medical;
    double bonus_pct;
    double bonus;
    double overtime_pay;
    double gross;
    double tax;
    double rssb;
    double absentded;
    double loan;
    double totalded;
    double net;
};

struct history {
    char timestamp[30];
    int empid;
    char month[15];
    char action[40];
    char details[120];
};

/* --- BUTTON & CONTROL IDS --- */
#define BTN_ADD        101
#define BTN_ATT        102
#define BTN_ALLOW      103
#define BTN_CALC       104
#define BTN_SLIP       105
#define BTN_UPDATE     106
#define BTN_TERM       107
#define BTN_REPORT     108
#define BTN_DED        109
#define BTN_HIST       110
#define BTN_VIEW_EMP   111
#define BTN_VIEW_ATT   112
#define BTN_CLEAR      113

#define POP_LISTVIEW   301
#define POP_EDIT       302
#define POP_EXPORT_TXT 303
#define POP_CLOSE      304
#define POP_REFRESH    305
#define POP_LOAD_SEL   306

/* --- SHARED DATA ARRAYS --- */
extern struct employee emp[MAX_EMP];
extern int empcount;

extern struct attendance att[MAX_ATT];
extern int attcount;

extern struct payroll pay[MAX_PAY];
extern int paycount;

extern struct history hist[MAX_HIST];
extern int histcount;

/SHARED WINDOW HANDLES
extern HINSTANCE g_hInst;
extern HWND hMainWnd;
extern HWND hPopupWnd;
extern HWND hPopList;
extern HWND hPopEdit;

extern HWND hid, hname, hnid, hdept, htitle, htype, hdate, hbank, hsal, hstatus;
extern HWND hmonth, hworkrd, habsent, hot, htrasn, hmed, hbonus, hloan, hfilter;

// FUNCTIONS IN storage.c
void get_now_str(char *buf);
void add_history(int empid, const char *month, const char *action, const char *details);
int is_valid_date(const char *dstr);
int is_valid_month(const char *mstr);
int findemp(int id);
int findemp_nid(const char *nid);
int find_att(int empid, const char *month);
int find_pay(int empid, const char *month);
double caltax(double gross);
void savedata(void);
void loaddata(void);

//FUNCTIONS IN reports_popup.c
void fill_inputs_from_emp_id(int empid);
void populate_popup_listview(void);
void refresh_popup_content(void);
void show_output_popup(HWND parent, int mode, const char *title, const char *text, const char *export_fname);
void build_report_text(const char *month_in, char *out_buf, size_t out_sz, char *out_fname, size_t fname_sz);
void build_attendance_text(const char *month_filter, char *out_buf, size_t out_sz);
void build_deductions_text(int empid, const char *month, char *out_buf, size_t out_sz);
void build_history_text(const char *flt, char *out_buf, size_t out_sz);

#endif