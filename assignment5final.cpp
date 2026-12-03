#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EMP  200
#define MAX_ATT  1000
#define MAX_PAY  1000
#define MAX_LOG  2000
#define MIN_WAGE 100000.0

/* --- STRUCTURES --- */
struct Employee {
    int id;
    char name[100];
    char nationalId[25];
    char dept[30];
    char title[50];
    char type[20];
    char joinDate[15];
    char bank[30];
    double salary;
    double transport;
    double medical;
    char status[20];
};

struct Attendance {
    int empId;
    char month[10];
    int worked;
    int absent;
    double overtime;
};

struct Payroll {
    int empId;
    char month[10];
    double basic;
    double housing;
    double transport;
    double medical;
    double bonusPct;
    double bonus;
    double overtimePay;
    double gross;
    double tax;
    double rssb;
    double absentDed;
    double loan;
    double totalDed;
    double net;
};

struct History {
    char timeStr[30];
    int empId;
    char month[10];
    char action[40];
    char note[150];
};

/* --- BUTTON & CONTROL IDs --- */
#define BTN_ADD      101
#define BTN_REFRESH  102
#define BTN_ATT      103
#define BTN_ALLOW    104
#define BTN_CALC     105
#define BTN_DED      106
#define BTN_SLIP     107
#define BTN_UPDATE   108
#define BTN_TERM     109
#define BTN_HIST     110
#define BTN_REPORT   111
#define LIST_EMP     201
#define LIST_ATT     202

/* --- GLOBAL DATA --- */
struct Employee emp[MAX_EMP];
int empCount = 0;

struct Attendance att[MAX_ATT];
int attCount = 0;

struct Payroll pay[MAX_PAY];
int payCount = 0;

struct History hist[MAX_LOG];
int histCount = 0;

/* --- INPUT & TABLE HANDLES --- */
HWND hId, hName, hNid, hDept, hTitle, hType, hDate, hBank, hSal, hStatus;
HWND hMonth, hWorked, hAbsent, hOt, hTrans, hMed, hBonus, hLoan, hFilter;
HWND hListEmp, hListAtt;

/* --- HELPER FUNCTIONS --- */
void getNowText(char *out) {
    time_t t = time(NULL);
    struct tm *tmInfo = localtime(&t);
    if (tmInfo != NULL) {
        strftime(out, 25, "%Y-%m-%d %H:%M:%S", tmInfo);
    } else {
        strcpy(out, "2026-11-24 12:00:00");
    }
}

void logAction(int empId, const char *month, const char *action, const char *note) {
    if (histCount >= MAX_LOG) return;
    getNowText(hist[histCount].timeStr);
    hist[histCount].empId = empId;
    strcpy(hist[histCount].month, (month && month[0]) ? month : "11-2026");
    strcpy(hist[histCount].action, action);
    strcpy(hist[histCount].note, note);
    histCount++;
}

int isValidDate(const char *dStr) {
    int d = 0, m = 0, y = 0;
    if (sscanf(dStr, "%d-%d-%d", &d, &m, &y) != 3) return 0;
    if (y < 1950 || m < 1 || m > 12 || d < 1 || d > 31) return 0;
    if (y > 2026) return 0;
    if (y == 2026 && m > 11) return 0;
    if (y == 2026 && m == 11 && d > 24) return 0;
    return 1;
}

int isValidMonth(const char *mStr) {
    int m = 0, y = 0;
    if (sscanf(mStr, "%d-%d", &m, &y) != 2) return 0;
    return (m >= 1 && m <= 12 && y >= 2000 && y <= 2100);
}

int findEmpById(int id) {
    int i;
    for (i = 0; i < empCount; i++) {
        if (emp[i].id == id) return i;
    }
    return -1;
}

int findEmpByNid(const char *nid) {
    int i;
    for (i = 0; i < empCount; i++) {
        if (strcmp(emp[i].nationalId, nid) == 0) return i;
    }
    return -1;
}

int findAttIndex(int empId, const char *month) {
    int i;
    for (i = attCount - 1; i >= 0; i--) {
        if (att[i].empId == empId && strcmp(att[i].month, month) == 0) return i;
    }
    return -1;
}

int findPayIndex(int empId, const char *month) {
    int i;
    for (i = payCount - 1; i >= 0; i--) {
        if (pay[i].empId == empId && strcmp(pay[i].month, month) == 0) return i;
    }
    return -1;
}

double calcProgressiveTax(double gross) {
    if (gross <= 60000.0) return 0.0;
    if (gross <= 100000.0) return (gross - 60000.0) * 0.20;
    return (40000.0 * 0.20) + ((gross - 100000.0) * 0.30);
}

/* --- FILE SAVE & LOAD --- */
void saveAll() {
    FILE *f;
    f = fopen("employees.dat", "wb");
    if (f) { fwrite(&empCount, sizeof(int), 1, f); fwrite(emp, sizeof(struct Employee), empCount, f); fclose(f); }

    f = fopen("attendance.dat", "wb");
    if (f) { fwrite(&attCount, sizeof(int), 1, f); fwrite(att, sizeof(struct Attendance), attCount, f); fclose(f); }

    f = fopen("payroll.dat", "wb");
    if (f) { fwrite(&payCount, sizeof(int), 1, f); fwrite(pay, sizeof(struct Payroll), payCount, f); fclose(f); }

    f = fopen("history.dat", "wb");
    if (f) { fwrite(&histCount, sizeof(int), 1, f); fwrite(hist, sizeof(struct History), histCount, f); fclose(f); }
}

void loadAll() {
    FILE *f;
    int n = 0;

    empCount = 0;
    f = fopen("employees.dat", "rb");
    if (f) {
        if (fread(&n, sizeof(int), 1, f) == 1 && n > 0 && n <= MAX_EMP)
            empCount = (int)fread(emp, sizeof(struct Employee), n, f);
        fclose(f);
    }

    attCount = 0;
    f = fopen("attendance.dat", "rb");
    if (f) {
        if (fread(&n, sizeof(int), 1, f) == 1 && n > 0 && n <= MAX_ATT)
            attCount = (int)fread(att, sizeof(struct Attendance), n, f);
        fclose(f);
    }

    payCount = 0;
    f = fopen("payroll.dat", "rb");
    if (f) {
        if (fread(&n, sizeof(int), 1, f) == 1 && n > 0 && n <= MAX_PAY)
            payCount = (int)fread(pay, sizeof(struct Payroll), n, f);
        fclose(f);
    }

    histCount = 0;
    f = fopen("history.dat", "rb");
    if (f) {
        if (fread(&n, sizeof(int), 1, f) == 1 && n > 0 && n <= MAX_LOG)
            histCount = (int)fread(hist, sizeof(struct History), n, f);
        fclose(f);
    }
}

/* --- TABLE DISPLAY --- */
void refreshTables() {
    int i, c;
    char idBuf[20], salBuf[30], wBuf[15], aBuf[15], otBuf[20];
    LVITEM lvi;

    ListView_DeleteAllItems(hListEmp);
    for (i = 0; i < empCount; i++) {
        sprintf(idBuf, "%d", emp[i].id);
        sprintf(salBuf, "%.2f", emp[i].salary);

        ZeroMemory(&lvi, sizeof(lvi));
        lvi.mask = LVIF_TEXT;
        lvi.iItem = i;
        lvi.pszText = idBuf;
        ListView_InsertItem(hListEmp, &lvi);

        ListView_SetItemText(hListEmp, i, 1, emp[i].name);
        ListView_SetItemText(hListEmp, i, 2, emp[i].dept);
        ListView_SetItemText(hListEmp, i, 3, emp[i].title);
        ListView_SetItemText(hListEmp, i, 4, emp[i].type);
        ListView_SetItemText(hListEmp, i, 5, salBuf);
        ListView_SetItemText(hListEmp, i, 6, emp[i].status);
    }

    ListView_DeleteAllItems(hListAtt);
    for (i = 0; i < attCount; i++) {
        sprintf(idBuf, "%d", att[i].empId);
        sprintf(wBuf, "%d", att[i].worked);
        sprintf(aBuf, "%d", att[i].absent);
        sprintf(otBuf, "%.1f", att[i].overtime);

        ZeroMemory(&lvi, sizeof(lvi));
        lvi.mask = LVIF_TEXT;
        lvi.iItem = i;
        lvi.pszText = idBuf;
        ListView_InsertItem(hListAtt, &lvi);

        ListView_SetItemText(hListAtt, i, 1, att[i].month);
        ListView_SetItemText(hListAtt, i, 2, wBuf);
        ListView_SetItemText(hListAtt, i, 3, aBuf);
        ListView_SetItemText(hListAtt, i, 4, otBuf);
    }
    c = 0;
    (void)c;
}

void createTables(HWND hwnd) {
    LVCOLUMN lvc;
    const char *empCols[7] = {"ID", "Full Name", "Dept", "Job Title", "Type", "Basic Salary", "Status"};
    int empW[7] = {50, 145, 75, 100, 80, 95, 75};
    const char *attCols[5] = {"Emp ID", "Month", "Worked", "Absent", "OT Hrs"};
    int attW[5] = {65, 75, 65, 65, 70};
    int i;

    hListEmp = CreateWindow(WC_LISTVIEW, "", WS_VISIBLE | WS_CHILD | WS_BORDER | LVS_REPORT | LVS_SINGLESEL,
                            15, 360, 625, 215, hwnd, (HMENU)LIST_EMP, NULL, NULL);
    ListView_SetExtendedListViewStyle(hListEmp, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    ZeroMemory(&lvc, sizeof(lvc));
    lvc.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
    for (i = 0; i < 7; i++) {
        lvc.iSubItem = i;
        lvc.pszText = (LPSTR)empCols[i];
        lvc.cx = empW[i];
        ListView_InsertColumn(hListEmp, i, &lvc);
    }

    hListAtt = CreateWindow(WC_LISTVIEW, "", WS_VISIBLE | WS_CHILD | WS_BORDER | LVS_REPORT | LVS_SINGLESEL,
                            650, 360, 345, 215, hwnd, (HMENU)LIST_ATT, NULL, NULL);
    ListView_SetExtendedListViewStyle(hListAtt, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    for (i = 0; i < 5; i++) {
        lvc.iSubItem = i;
        lvc.pszText = (LPSTR)attCols[i];
        lvc.cx = attW[i];
        ListView_InsertColumn(hListAtt, i, &lvc);
    }
}

/* --- CORE ACTIONS --- */
void addEmployee(HWND hwnd) {
    char bId[20], bSal[20];
    struct Employee e;

    if (empCount >= MAX_EMP) {
        MessageBox(hwnd, "Employee storage is full.", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    GetWindowText(hId, bId, 20);
    GetWindowText(hName, e.name, 100);
    GetWindowText(hNid, e.nationalId, 25);
    GetWindowText(hDept, e.dept, 30);
    GetWindowText(hTitle, e.title, 50);
    GetWindowText(hType, e.type, 20);
    GetWindowText(hDate, e.joinDate, 15);
    GetWindowText(hBank, e.bank, 30);
    GetWindowText(hSal, bSal, 20);
    GetWindowText(hStatus, e.status, 20);

    e.id = atoi(bId);
    e.salary = atof(bSal);

    if (e.id <= 0 || findEmpById(e.id) != -1) {
        MessageBox(hwnd, "Employee ID must be a unique positive number.", "Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }
    if (strlen(e.name) == 0) {
        MessageBox(hwnd, "Full Name is required.", "Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }
    if (strlen(e.nationalId) == 0 || findEmpByNid(e.nationalId) != -1) {
        MessageBox(hwnd, "National ID is required and must be unique.", "Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }
    if (!isValidDate(e.joinDate)) {
        MessageBox(hwnd, "Join Date (DD-MM-YYYY) cannot be a future or invalid date.", "Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }
    if (e.salary <= 0.0) {
        MessageBox(hwnd, "Basic Salary must be greater than 0.", "Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }

    if (strlen(e.title) == 0) strcpy(e.title, "Staff");
    if (strlen(e.bank) == 0) strcpy(e.bank, "N/A");
    e.transport = 15000.0;
    e.medical = 10000.0;

    emp[empCount++] = e;
    logAction(e.id, "11-2026", "Register", e.name);
    saveAll();
    refreshTables();
    MessageBox(hwnd, "Employee added and saved.", "Success", MB_OK | MB_ICONINFORMATION);
}

void saveAttendance(HWND hwnd) {
    char bId[20], bW[15], bA[15], bOt[15];
    struct Attendance a;

    if (attCount >= MAX_ATT) return;
    GetWindowText(hId, bId, 20);
    a.empId = atoi(bId);
    if (findEmpById(a.empId) == -1) {
        MessageBox(hwnd, "Employee ID not found.", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    GetWindowText(hMonth, a.month, 10);
    if (!isValidMonth(a.month)) {
        MessageBox(hwnd, "Pay Month must follow MM-YYYY.", "Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }

    GetWindowText(hWorked, bW, 15);
    GetWindowText(hAbsent, bA, 15);
    GetWindowText(hOt, bOt, 15);

    a.worked = atoi(bW);
    a.absent = atoi(bA);
    a.overtime = atof(bOt);

    if (a.worked < 0 || a.absent < 0 || (a.worked + a.absent) > 22) {
        MessageBox(hwnd, "Days worked + days absent cannot exceed 22.", "Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }
    if (a.overtime < 0.0 || a.overtime > 60.0) {
        MessageBox(hwnd, "Overtime hours must be between 0 and 60.", "Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }

    att[attCount++] = a;
    logAction(a.empId, a.month, "Attendance", "Recorded attendance and overtime");
    saveAll();
    refreshTables();
    MessageBox(hwnd, "Attendance saved.", "Success", MB_OK | MB_ICONINFORMATION);
}

void saveAllowances(HWND hwnd) {
    char bId[20], bTr[20], bMed[20], info[250];
    int idx;
    double tr, md;

    GetWindowText(hId, bId, 20);
    idx = findEmpById(atoi(bId));
    if (idx == -1) {
        MessageBox(hwnd, "Employee ID not found.", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    GetWindowText(hTrans, bTr, 20);
    GetWindowText(hMed, bMed, 20);
    tr = atof(bTr);
    md = atof(bMed);

    if (tr < 0.0 || md < 0.0) {
        MessageBox(hwnd, "Allowances cannot be negative.", "Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }

    emp[idx].transport = tr;
    emp[idx].medical = md;
    logAction(emp[idx].id, "11-2026", "Allowances", "Updated transport & medical allowances");
    saveAll();

    sprintf(info, "Allowances for %s:\nHousing (15%%): %.2f\nTransport: %.2f\nMedical: %.2f",
            emp[idx].name, emp[idx].salary * 0.15, tr, md);
    MessageBox(hwnd, info, "Allowances Saved", MB_OK | MB_ICONINFORMATION);
}

void calculateSalary(HWND hwnd) {
    char bId[20], month[10], bBonus[20], bLoan[20], msg[650];
    int id, idx, attIdx, absent = 0;
    double ot = 0.0, bonusPct, loan;
    struct Payroll p;

    if (payCount >= MAX_PAY) return;
    GetWindowText(hId, bId, 20);
    GetWindowText(hMonth, month, 10);
    GetWindowText(hBonus, bBonus, 20);
    GetWindowText(hLoan, bLoan, 20);

    id = atoi(bId);
    idx = findEmpById(id);
    if (idx == -1) {
        MessageBox(hwnd, "Employee ID not found.", "Error", MB_OK | MB_ICONERROR);
        return;
    }
    if (_stricmp(emp[idx].status, "Terminated") == 0) {
        MessageBox(hwnd, "Terminated employees cannot be paid.", "Error", MB_OK | MB_ICONERROR);
        return;
    }
    if (!isValidMonth(month)) {
        MessageBox(hwnd, "Pay Month must follow MM-YYYY.", "Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }
    if (findPayIndex(id, month) != -1) {
        MessageBox(hwnd, "Duplicate payment: employee already paid for this month.", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    bonusPct = atof(bBonus);
    loan = atof(bLoan);
    if (bonusPct < 0.0 || bonusPct > 20.0) {
        MessageBox(hwnd, "Bonus %% must be between 0 and 20.", "Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }
    if (loan < 0.0) {
        MessageBox(hwnd, "Loan repayment cannot be negative.", "Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }

    attIdx = findAttIndex(id, month);
    if (attIdx != -1) {
        absent = att[attIdx].absent;
        ot = att[attIdx].overtime;
    }

    p.empId = id;
    strcpy(p.month, month);
    p.basic = emp[idx].salary;
    p.housing = p.basic * 0.15;
    p.transport = emp[idx].transport;
    p.medical = emp[idx].medical;
    p.bonusPct = bonusPct;
    p.bonus = p.basic * (bonusPct / 100.0);
    p.overtimePay = ot * (p.basic / 176.0) * 1.5;
    p.gross = p.basic + p.housing + p.transport + p.medical + p.bonus + p.overtimePay;

    p.tax = calcProgressiveTax(p.gross);
    p.rssb = p.basic * 0.03;
    p.absentDed = absent * (p.basic / 22.0);
    p.loan = loan;
    p.totalDed = p.tax + p.rssb + p.absentDed + p.loan;

    if (p.totalDed > p.gross) {
        MessageBox(hwnd, "Total deductions exceed Gross Salary! Not saved.", "Deductions Error", MB_OK | MB_ICONERROR);
        return;
    }

    p.net = p.gross - p.totalDed;
    pay[payCount++] = p;
    logAction(id, month, "Salary Calculation", "Calculated monthly net salary");
    saveAll();

    sprintf(msg,
            "Employee: %s (%d) | Month: %s\n"
            "Basic: %.2f | Housing: %.2f | Transport: %.2f | Medical: %.2f\n"
            "Bonus (%.1f%%): %.2f | Overtime: %.2f\n"
            "GROSS SALARY: %.2f\n"
            "-----------------------------\n"
            "Tax: %.2f | RSSB (3%%): %.2f | Absence: %.2f | Loan: %.2f\n"
            "TOTAL DEDUCTIONS: %.2f\n"
            "NET SALARY: %.2f",
            emp[idx].name, id, month, p.basic, p.housing, p.transport, p.medical,
            p.bonusPct, p.bonus, p.overtimePay, p.gross, p.tax, p.rssb,
            p.absentDed, p.loan, p.totalDed, p.net);
    MessageBox(hwnd, msg, "Salary Breakdown", MB_OK | MB_ICONINFORMATION);
}

void viewDeductions(HWND hwnd) {
    char bId[20], month[10], out[450];
    int id, pIdx;

    GetWindowText(hId, bId, 20);
    GetWindowText(hMonth, month, 10);
    id = atoi(bId);
    pIdx = findPayIndex(id, month);

    if (pIdx == -1) {
        MessageBox(hwnd, "No payroll calculation found for this ID and month.", "Deductions", MB_OK | MB_ICONINFORMATION);
        return;
    }

    sprintf(out,
            "DEDUCTIONS (Emp ID: %d | Month: %s)\n"
            "-------------------------------------\n"
            "Income Tax       : %.2f\n"
            "Social Security  : %.2f\n"
            "Absence Deduction: %.2f\n"
            "Loan Repayment   : %.2f\n"
            "-------------------------------------\n"
            "Total Deductions : %.2f",
            id, month, pay[pIdx].tax, pay[pIdx].rssb,
            pay[pIdx].absentDed, pay[pIdx].loan, pay[pIdx].totalDed);
    MessageBox(hwnd, out, "Deductions Breakdown", MB_OK | MB_ICONINFORMATION);
}

void generatePayslip(HWND hwnd) {
    char bId[20], month[10], slip[850], fileName[60];
    int id, idx, pIdx;
    FILE *f;

    GetWindowText(hId, bId, 20);
    GetWindowText(hMonth, month, 10);
    id = atoi(bId);
    idx = findEmpById(id);
    pIdx = findPayIndex(id, month);

    if (idx == -1 || pIdx == -1) {
        MessageBox(hwnd, "Calculate salary first before generating payslip.", "Error", MB_OK | MB_ICONWARNING);
        return;
    }

    sprintf(slip,
            "============== EMPLOYEE PAYSLIP ==============\n"
            "ID: %d | Name: %s\n"
            "Dept: %s | Title: %s | Month: %s\n"
            "Bank Account: %s\n"
            "----------------------------------------------\n"
            "Basic: %.2f | Housing: %.2f\n"
            "Transport: %.2f | Medical: %.2f\n"
            "Bonus: %.2f | Overtime: %.2f\n"
            "GROSS SALARY: %.2f\n"
            "----------------------------------------------\n"
            "Tax: %.2f | RSSB: %.2f\n"
            "Absence Ded.: %.2f | Loan: %.2f\n"
            "TOTAL DEDUCTIONS: %.2f\n"
            "==============================================\n"
            "NET SALARY: %.2f",
            id, emp[idx].name, emp[idx].dept, emp[idx].title, month, emp[idx].bank,
            pay[pIdx].basic, pay[pIdx].housing, pay[pIdx].transport, pay[pIdx].medical,
            pay[pIdx].bonus, pay[pIdx].overtimePay, pay[pIdx].gross,
            pay[pIdx].tax, pay[pIdx].rssb, pay[pIdx].absentDed, pay[pIdx].loan,
            pay[pIdx].totalDed, pay[pIdx].net);

    sprintf(fileName, "payslip_%d_%s.txt", id, month);
    f = fopen(fileName, "w");
    if (f) {
        fprintf(f, "%s\n", slip);
        fclose(f);
    }
    logAction(id, month, "Payslip", fileName);
    saveAll();
    MessageBox(hwnd, slip, "Employee Payslip", MB_OK | MB_ICONINFORMATION);
}

void updateEmployee(HWND hwnd) {
    char bId[20], bSal[20], note[120];
    int idx;
    double oldSal, newSal;

    GetWindowText(hId, bId, 20);
    idx = findEmpById(atoi(bId));
    if (idx == -1) {
        MessageBox(hwnd, "Employee ID not found.", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    GetWindowText(hSal, bSal, 20);
    newSal = atof(bSal);
    if (newSal <= 0.0) {
        MessageBox(hwnd, "Basic Salary must be > 0.", "Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }

    oldSal = emp[idx].salary;
    GetWindowText(hDept, emp[idx].dept, 30);
    GetWindowText(hTitle, emp[idx].title, 50);
    GetWindowText(hType, emp[idx].type, 20);
    GetWindowText(hStatus, emp[idx].status, 20);
    emp[idx].salary = newSal;

    if (oldSal != newSal) {
        sprintf(note, "Salary changed from %.2f to %.2f", oldSal, newSal);
        logAction(emp[idx].id, "11-2026", "Salary Change", note);
    } else {
        logAction(emp[idx].id, "11-2026", "Update", "Updated employee profile");
    }

    saveAll();
    refreshTables();
    MessageBox(hwnd, "Employee updated.", "Success", MB_OK | MB_ICONINFORMATION);
}

void terminateEmployee(HWND hwnd) {
    char bId[20], q[200];
    int idx;

    GetWindowText(hId, bId, 20);
    idx = findEmpById(atoi(bId));
    if (idx == -1) {
        MessageBox(hwnd, "Employee ID not found.", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    sprintf(q, "Mark %s (ID %d) as Terminated?", emp[idx].name, emp[idx].id);
    if (MessageBox(hwnd, q, "Confirm Termination", MB_YESNO | MB_ICONQUESTION) == IDYES) {
        strcpy(emp[idx].status, "Terminated");
        logAction(emp[idx].id, "11-2026", "Termination", emp[idx].name);
        saveAll();
        refreshTables();
        MessageBox(hwnd, "Employee marked Terminated.", "Done", MB_OK | MB_ICONINFORMATION);
    }
}

void showHistory(HWND hwnd) {
    char filter[40], buf[3800], line[250];
    int fId, i, shown = 0;

    GetWindowText(hFilter, filter, 40);
    fId = atoi(filter);
    strcpy(buf, "Time | EmpID | Month | Action | Note\n------------------------------------------------\n");

    for (i = 0; i < histCount; i++) {
        int ok = 1;
        if (strlen(filter) > 0) {
            if (fId > 0) ok = (hist[i].empId == fId);
            else ok = (strcmp(hist[i].month, filter) == 0);
        }
        if (ok) {
            sprintf(line, "%s | %d | %s | %s | %s\n",
                    hist[i].timeStr, hist[i].empId, hist[i].month, hist[i].action, hist[i].note);
            if (strlen(buf) + strlen(line) < sizeof(buf) - 1) {
                strcat(buf, line);
                shown++;
            }
        }
    }
    if (shown == 0) strcat(buf, "No matching history entries.\n");
    MessageBox(hwnd, buf, "Payroll History", MB_OK | MB_ICONINFORMATION);
}

void monthlyReport(HWND hwnd) {
    char month[10], rep[1500], absentList[500], abLine[100], fileName[60];
    const char *deptNames[5] = {"Finance", "IT", "Sales", "Operations", "HR"};
    int i, dIdx, pIdx, aIdx, active = 0, topId = -1, maxDept = 0;
    int deptCnt[5] = {0};
    double deptCost[5] = {0.0};
    double totGross = 0.0, totDed = 0.0, totNet = 0.0, totTax = 0.0, totRssb = 0.0, topNet = -1.0;
    FILE *f;

    GetWindowText(hMonth, month, 10);
    if (!isValidMonth(month)) strcpy(month, "11-2026");
    absentList[0] = '\0';

    for (i = 0; i < empCount; i++) {
        if (_stricmp(emp[i].status, "Terminated") == 0) continue;
        active++;

        dIdx = 0;
        if (_stricmp(emp[i].dept, "IT") == 0) dIdx = 1;
        else if (_stricmp(emp[i].dept, "Sales") == 0) dIdx = 2;
        else if (_stricmp(emp[i].dept, "Operations") == 0) dIdx = 3;
        else if (_stricmp(emp[i].dept, "HR") == 0) dIdx = 4;
        deptCnt[dIdx]++;

        pIdx = findPayIndex(emp[i].id, month);
        if (pIdx != -1) {
            totGross += pay[pIdx].gross;
            totDed += pay[pIdx].totalDed;
            totNet += pay[pIdx].net;
            totTax += pay[pIdx].tax;
            totRssb += pay[pIdx].rssb;
            deptCost[dIdx] += pay[pIdx].net;
            if (pay[pIdx].net > topNet) {
                topNet = pay[pIdx].net;
                topId = emp[i].id;
            }
        }

        aIdx = findAttIndex(emp[i].id, month);
        if (aIdx != -1 && att[aIdx].absent > 3) {
            sprintf(abLine, "- %s (ID %d): %d days absent\n", emp[i].name, emp[i].id, att[aIdx].absent);
            if (strlen(absentList) + strlen(abLine) < sizeof(absentList) - 1) strcat(absentList, abLine);
        }
    }

    for (i = 1; i < 5; i++) {
        if (deptCost[i] > deptCost[maxDept]) maxDept = i;
    }

    i = findEmpById(topId);
    sprintf(rep,
            "=== MONTHLY PAYROLL REPORT (%s) ===\n"
            "Active Employees : %d (Fin:%d, IT:%d, Sal:%d, Ops:%d, HR:%d)\n"
            "Total Gross      : %.2f\n"
            "Total Deductions : %.2f\n"
            "Total Net Paid   : %.2f\n"
            "Total Income Tax : %.2f\n"
            "Total RSSB (3%%)  : %.2f\n"
            "Highest Paid     : %s (%.2f)\n"
            "Highest Cost Dept: %s (%.2f)\n"
            "Absent > 3 Days  :\n%s",
            month, active, deptCnt[0], deptCnt[1], deptCnt[2], deptCnt[3], deptCnt[4],
            totGross, totDed, totNet, totTax, totRssb,
            (i != -1) ? emp[i].name : "N/A", (topNet >= 0.0) ? topNet : 0.0,
            deptNames[maxDept], deptCost[maxDept],
            strlen(absentList) ? absentList : "None\n");

    sprintf(fileName, "report_%s.txt", month);
    f = fopen(fileName, "w");
    if (f) {
        fprintf(f, "%s\n", rep);
        fclose(f);
    }
    logAction(0, month, "Monthly Report", fileName);
    saveAll();
    MessageBox(hwnd, rep, "Monthly Report", MB_OK | MB_ICONINFORMATION);
}

/* --- CREATE FORM & BUTTONS --- */
void createControls(HWND hwnd) {
    int y = 36, dy = 28;

    CreateWindow("STATIC", "EMPLOYEE PAYROLL MANAGEMENT SYSTEM",
                 WS_VISIBLE | WS_CHILD | SS_CENTER, 15, 8, 980, 22, hwnd, NULL, NULL, NULL);

    CreateWindow("STATIC", "Employee ID:", WS_VISIBLE | WS_CHILD, 15, y, 120, 20, hwnd, NULL, NULL, NULL);
    hId = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER, 140, y - 2, 175, 22, hwnd, NULL, NULL, NULL);
    CreateWindow("STATIC", "Pay Month (MM-YYYY):", WS_VISIBLE | WS_CHILD, 335, y, 140, 20, hwnd, NULL, NULL, NULL);
    hMonth = CreateWindow("EDIT", "11-2026", WS_VISIBLE | WS_CHILD | WS_BORDER, 480, y - 2, 175, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Full Name:", WS_VISIBLE | WS_CHILD, 15, y, 120, 20, hwnd, NULL, NULL, NULL);
    hName = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER, 140, y - 2, 175, 22, hwnd, NULL, NULL, NULL);
    CreateWindow("STATIC", "Days Worked (<=22):", WS_VISIBLE | WS_CHILD, 335, y, 140, 20, hwnd, NULL, NULL, NULL);
    hWorked = CreateWindow("EDIT", "22", WS_VISIBLE | WS_CHILD | WS_BORDER, 480, y - 2, 175, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "National ID:", WS_VISIBLE | WS_CHILD, 15, y, 120, 20, hwnd, NULL, NULL, NULL);
    hNid = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER, 140, y - 2, 175, 22, hwnd, NULL, NULL, NULL);
    CreateWindow("STATIC", "Days Absent:", WS_VISIBLE | WS_CHILD, 335, y, 140, 20, hwnd, NULL, NULL, NULL);
    hAbsent = CreateWindow("EDIT", "0", WS_VISIBLE | WS_CHILD | WS_BORDER, 480, y - 2, 175, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Department:", WS_VISIBLE | WS_CHILD, 15, y, 120, 20, hwnd, NULL, NULL, NULL);
    hDept = CreateWindow("EDIT", "IT", WS_VISIBLE | WS_CHILD | WS_BORDER, 140, y - 2, 175, 22, hwnd, NULL, NULL, NULL);
    CreateWindow("STATIC", "Overtime Hrs (0-60):", WS_VISIBLE | WS_CHILD, 335, y, 140, 20, hwnd, NULL, NULL, NULL);
    hOt = CreateWindow("EDIT", "0", WS_VISIBLE | WS_CHILD | WS_BORDER, 480, y - 2, 175, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Job Title:", WS_VISIBLE | WS_CHILD, 15, y, 120, 20, hwnd, NULL, NULL, NULL);
    hTitle = CreateWindow("EDIT", "Engineer", WS_VISIBLE | WS_CHILD | WS_BORDER, 140, y - 2, 175, 22, hwnd, NULL, NULL, NULL);
    CreateWindow("STATIC", "Transport Allow.:", WS_VISIBLE | WS_CHILD, 335, y, 140, 20, hwnd, NULL, NULL, NULL);
    hTrans = CreateWindow("EDIT", "15000", WS_VISIBLE | WS_CHILD | WS_BORDER, 480, y - 2, 175, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Emp Type:", WS_VISIBLE | WS_CHILD, 15, y, 120, 20, hwnd, NULL, NULL, NULL);
    hType = CreateWindow("EDIT", "Permanent", WS_VISIBLE | WS_CHILD | WS_BORDER, 140, y - 2, 175, 22, hwnd, NULL, NULL, NULL);
    CreateWindow("STATIC", "Medical Allow.:", WS_VISIBLE | WS_CHILD, 335, y, 140, 20, hwnd, NULL, NULL, NULL);
    hMed = CreateWindow("EDIT", "10000", WS_VISIBLE | WS_CHILD | WS_BORDER, 480, y - 2, 175, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Joining (DD-MM-YYYY):", WS_VISIBLE | WS_CHILD, 15, y, 125, 20, hwnd, NULL, NULL, NULL);
    hDate = CreateWindow("EDIT", "01-11-2026", WS_VISIBLE | WS_CHILD | WS_BORDER, 140, y - 2, 175, 22, hwnd, NULL, NULL, NULL);
    CreateWindow("STATIC", "Bonus % (0-20):", WS_VISIBLE | WS_CHILD, 335, y, 140, 20, hwnd, NULL, NULL, NULL);
    hBonus = CreateWindow("EDIT", "0", WS_VISIBLE | WS_CHILD | WS_BORDER, 480, y - 2, 175, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Bank Account:", WS_VISIBLE | WS_CHILD, 15, y, 120, 20, hwnd, NULL, NULL, NULL);
    hBank = CreateWindow("EDIT", "4000123456", WS_VISIBLE | WS_CHILD | WS_BORDER, 140, y - 2, 175, 22, hwnd, NULL, NULL, NULL);
    CreateWindow("STATIC", "Loan Repayment:", WS_VISIBLE | WS_CHILD, 335, y, 140, 20, hwnd, NULL, NULL, NULL);
    hLoan = CreateWindow("EDIT", "0", WS_VISIBLE | WS_CHILD | WS_BORDER, 480, y - 2, 175, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Basic Salary:", WS_VISIBLE | WS_CHILD, 15, y, 120, 20, hwnd, NULL, NULL, NULL);
    hSal = CreateWindow("EDIT", "150000", WS_VISIBLE | WS_CHILD | WS_BORDER, 140, y - 2, 175, 22, hwnd, NULL, NULL, NULL);
    CreateWindow("STATIC", "History Filter (ID/Mo):", WS_VISIBLE | WS_CHILD, 335, y, 140, 20, hwnd, NULL, NULL, NULL);
    hFilter = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER, 480, y - 2, 175, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Status:", WS_VISIBLE | WS_CHILD, 15, y, 120, 20, hwnd, NULL, NULL, NULL);
    hStatus = CreateWindow("EDIT", "Active", WS_VISIBLE | WS_CHILD | WS_BORDER, 140, y - 2, 175, 22, hwnd, NULL, NULL, NULL);

    /* Action Buttons */
    CreateWindow("BUTTON", "Add Employee", WS_VISIBLE | WS_CHILD, 685, 36, 148, 30, hwnd, (HMENU)BTN_ADD, NULL, NULL);
    CreateWindow("BUTTON", "Refresh Table", WS_VISIBLE | WS_CHILD, 845, 36, 148, 30, hwnd, (HMENU)BTN_REFRESH, NULL, NULL);
    CreateWindow("BUTTON", "Record Attendance", WS_VISIBLE | WS_CHILD, 685, 74, 148, 30, hwnd, (HMENU)BTN_ATT, NULL, NULL);
    CreateWindow("BUTTON", "Save Allowances", WS_VISIBLE | WS_CHILD, 845, 74, 148, 30, hwnd, (HMENU)BTN_ALLOW, NULL, NULL);
    CreateWindow("BUTTON", "Calculate Salary", WS_VISIBLE | WS_CHILD, 685, 112, 148, 30, hwnd, (HMENU)BTN_CALC, NULL, NULL);
    CreateWindow("BUTTON", "View Deductions", WS_VISIBLE | WS_CHILD, 845, 112, 148, 30, hwnd, (HMENU)BTN_DED, NULL, NULL);
    CreateWindow("BUTTON", "Generate Payslip", WS_VISIBLE | WS_CHILD, 685, 150, 148, 30, hwnd, (HMENU)BTN_SLIP, NULL, NULL);
    CreateWindow("BUTTON", "Update Employee", WS_VISIBLE | WS_CHILD, 845, 150, 148, 30, hwnd, (HMENU)BTN_UPDATE, NULL, NULL);
    CreateWindow("BUTTON", "Terminate Emp", WS_VISIBLE | WS_CHILD, 685, 188, 148, 30, hwnd, (HMENU)BTN_TERM, NULL, NULL);
    CreateWindow("BUTTON", "Payroll History", WS_VISIBLE | WS_CHILD, 845, 188, 148, 30, hwnd, (HMENU)BTN_HIST, NULL, NULL);
    CreateWindow("BUTTON", "Monthly Report", WS_VISIBLE | WS_CHILD, 685, 226, 308, 30, hwnd, (HMENU)BTN_REPORT, NULL, NULL);

    CreateWindow("STATIC", "Employees Table (Min Wage Ref: 100,000)", WS_VISIBLE | WS_CHILD, 15, 338, 625, 20, hwnd, NULL, NULL, NULL);
    CreateWindow("STATIC", "Attendance & Overtime Table", WS_VISIBLE | WS_CHILD, 650, 338, 345, 20, hwnd, NULL, NULL, NULL);
}

/* --- WINDOW PROCEDURE --- */
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            loadAll();
            createControls(hwnd);
            createTables(hwnd);
            refreshTables();
            break;

        case WM_NOTIFY: {
            LPNMHDR nm = (LPNMHDR)lParam;
            if (nm->idFrom == LIST_EMP && nm->code == NM_CUSTOMDRAW) {
                LPNMLVCUSTOMDRAW cd = (LPNMLVCUSTOMDRAW)lParam;
                if (cd->nmcd.dwDrawStage == CDDS_PREPAINT) return CDRF_NOTIFYITEMDRAW;
                if (cd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT) {
                    int idx = (int)cd->nmcd.dwItemSpec;
                    if (idx >= 0 && idx < empCount) {
                        if (_stricmp(emp[idx].status, "Terminated") == 0) cd->clrText = RGB(130, 130, 130);
                        else if (_stricmp(emp[idx].type, "Intern") == 0) cd->clrText = RGB(0, 90, 210);
                        else if (emp[idx].salary < MIN_WAGE) cd->clrText = RGB(200, 20, 20);
                    }
                    return CDRF_NEWFONT;
                }
            }
            break;
        }

        case WM_COMMAND: {
            int id = LOWORD(wParam);
            if (id == BTN_ADD) addEmployee(hwnd);
            else if (id == BTN_REFRESH) refreshTables();
            else if (id == BTN_ATT) saveAttendance(hwnd);
            else if (id == BTN_ALLOW) saveAllowances(hwnd);
            else if (id == BTN_CALC) calculateSalary(hwnd);
            else if (id == BTN_DED) viewDeductions(hwnd);
            else if (id == BTN_SLIP) generatePayslip(hwnd);
            else if (id == BTN_UPDATE) updateEmployee(hwnd);
            else if (id == BTN_TERM) terminateEmployee(hwnd);
            else if (id == BTN_HIST) showHistory(hwnd);
            else if (id == BTN_REPORT) monthlyReport(hwnd);
            break;
        }

        case WM_DESTROY:
            saveAll();
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR args, int nShow) {
    INITCOMMONCONTROLSEX icex;
    WNDCLASS wc;
    HWND hwnd;
    MSG msg;

    icex.dwSize = sizeof(icex);
    icex.dwICC = ICC_LISTVIEW_CLASSES;
    InitCommonControlsEx(&icex);

    ZeroMemory(&wc, sizeof(wc));
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "PayrollSystemWin32";
    RegisterClass(&wc);

    hwnd = CreateWindow("PayrollSystemWin32", "Employee Payroll Management System",
                        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                        CW_USEDEFAULT, CW_USEDEFAULT, 1020, 630, NULL, NULL, hInst, NULL);

    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}