#include "payroll.h"

HINSTANCE g_hInst = NULL;
HWND hMainWnd = NULL;

HWND hid, hname, hnid, hdept, htitle, htype, hdate, hbank, hsal, hstatus;
HWND hmonth, hworkrd, habsent, hot, htrasn, hmed, hbonus, hloan, hfilter;

static void clear_inputs(void) {
    SetWindowText(hid, "");
    SetWindowText(hname, "");
    SetWindowText(hnid, "");
    SetWindowText(hsal, "");
    SetWindowText(habsent, "0");
    SetWindowText(hot, "0");
    SetWindowText(hbonus, "0");
    SetWindowText(hloan, "0");
}

static void addemployee(HWND hwnd) {
    char bid[20], bsal[20], m_now[15];
    struct employee e;

    if (empcount >= MAX_EMP) {
        MessageBox(hwnd, "Employee list is full!", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    GetWindowText(hid, bid, 20);
    GetWindowText(hsal, bsal, 20);
    e.id = atoi(bid);
    e.salary = atof(bsal);

    if (e.id <= 0 || findemp(e.id) != -1) {
        MessageBox(hwnd, "Invalid or duplicate employee id!", "Error", MB_OK | MB_ICONERROR);
        return;
    }
    if (e.salary <= 0.0) {
        MessageBox(hwnd, "Salary must be greater than 0!", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    GetWindowText(hname, e.name, 60);
    GetWindowText(hnid, e.nationalid, 25);
    GetWindowText(hdept, e.dept, 25);
    GetWindowText(htitle, e.title, 30);
    GetWindowText(htype, e.type, 25);
    GetWindowText(hdate, e.joindate, 20);
    GetWindowText(hbank, e.bank, 25);
    GetWindowText(hstatus, e.status, 20);
    GetWindowText(hmonth, m_now, 15);

    if (strlen(e.name) == 0 || strlen(e.nationalid) == 0) {
        MessageBox(hwnd, "Name and National ID are required!", "Error", MB_OK | MB_ICONERROR);
        return;
    }
    if (findemp_nid(e.nationalid) != -1) {
        MessageBox(hwnd, "National ID already exists!", "Error", MB_OK | MB_ICONERROR);
        return;
    }
    if (!is_valid_date(e.joindate)) {
        MessageBox(hwnd, "Invalid or future join date (use DD-MM-YYYY)!", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    if (strlen(e.dept) == 0) strcpy(e.dept, "IT");
    if (strlen(e.title) == 0) strcpy(e.title, "Staff");
    if (strlen(e.type) == 0) strcpy(e.type, "Permanent");
    if (strlen(e.bank) == 0) strcpy(e.bank, "N/A");
    if (strlen(e.status) == 0) strcpy(e.status, "Active");
    e.transport = 15000.0;
    e.medical = 10000.0;

    emp[empcount++] = e;
    add_history(e.id, is_valid_month(m_now) ? m_now : "12-2026", "Register", e.name);
    savedata();
    if (hPopupWnd && IsWindow(hPopupWnd)) populate_popup_listview();
    MessageBox(hwnd, "Employee added and saved!", "Success", MB_OK | MB_ICONINFORMATION);
}

static void save_attendance(HWND hwnd) {
    char bid[20], bw[15], ba[15], bot[15];
    struct attendance a;

    if (attcount >= MAX_ATT) return;
    GetWindowText(hid, bid, 20);
    a.empid = atoi(bid);
    int idx = findemp(a.empid);
    if (idx == -1) {
        MessageBox(hwnd, "Employee ID not found!", "Error", MB_OK | MB_ICONERROR);
        return;
    }
    if (_stricmp(emp[idx].status, "Terminated") == 0) {
        MessageBox(hwnd, "Cannot record attendance for a Terminated employee!", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    GetWindowText(hmonth, a.month, 15);
    if (!is_valid_month(a.month)) {
        MessageBox(hwnd, "Pay month must be MM-YYYY!", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    GetWindowText(hworkrd, bw, 15);
    GetWindowText(habsent, ba, 15);
    GetWindowText(hot, bot, 15);

    a.worked = atoi(bw);
    a.absent = atoi(ba);
    a.overtime = atof(bot);

    if (a.worked < 0 || a.absent < 0 || (a.worked + a.absent) > 22) {
        MessageBox(hwnd, "Worked + Absent days cannot exceed 22!", "Error", MB_OK | MB_ICONERROR);
        return;
    }
    if (a.overtime < 0.0 || a.overtime > 60.0) {
        MessageBox(hwnd, "Overtime hours must be between 0 and 60!", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    att[attcount++] = a;
    add_history(a.empid, a.month, "Attendance", "Recorded attendance & overtime");
    savedata();
    if (hPopupWnd && IsWindow(hPopupWnd)) populate_popup_listview();
    MessageBox(hwnd, "Attendance saved!", "Success", MB_OK | MB_ICONINFORMATION);
}

static void save_allowances(HWND hwnd) {
    char bid[20], btr[20], bmed[20], m_now[15], msg[240];
    int idx;
    double tr, md;

    GetWindowText(hid, bid, 20);
    idx = findemp(atoi(bid));
    if (idx == -1) {
        MessageBox(hwnd, "Employee ID not found!", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    GetWindowText(htrasn, btr, 20);
    GetWindowText(hmed, bmed, 20);
    GetWindowText(hmonth, m_now, 15);
    tr = atof(btr);
    md = atof(bmed);

    if (tr < 0.0 || md < 0.0) {
        MessageBox(hwnd, "Transport and Medical allowances must be >= 0!", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    emp[idx].transport = tr;
    emp[idx].medical = md;
    add_history(emp[idx].id, is_valid_month(m_now) ? m_now : "12-2026", "Allowances", "Updated transport & medical allowances");
    savedata();

    sprintf(msg, "Allowances updated for %s:\nHousing (15%%): %.2f\nTransport: %.2f\nMedical: %.2f",
            emp[idx].name, emp[idx].salary * 0.15, tr, md);
    MessageBox(hwnd, msg, "Allowances Saved", MB_OK | MB_ICONINFORMATION);
}

static void calculate_salary(HWND hwnd) {
    char bid[20], month[15], bbonus[20], bloan[20], msg[700];
    int id, idx, aidx, absent = 0;
    double ot = 0.0, b_pct, loan;
    struct payroll p;

    if (paycount >= MAX_PAY) return;
    GetWindowText(hid, bid, 20);
    GetWindowText(hmonth, month, 15);
    GetWindowText(hbonus, bbonus, 20);
    GetWindowText(hloan, bloan, 20);

    id = atoi(bid);
    idx = findemp(id);
    if (idx == -1) {
        MessageBox(hwnd, "Employee ID not found!", "Error", MB_OK | MB_ICONERROR);
        return;
    }
    if (_stricmp(emp[idx].status, "Terminated") == 0) {
        MessageBox(hwnd, "Terminated employees are excluded from payroll!", "Error", MB_OK | MB_ICONERROR);
        return;
    }
    if (!is_valid_month(month)) {
        MessageBox(hwnd, "Pay month must be MM-YYYY!", "Error", MB_OK | MB_ICONERROR);
        return;
    }
    if (find_pay(id, month) != -1) {
        MessageBox(hwnd, "Employee already paid for this month!", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    b_pct = atof(bbonus);
    loan = atof(bloan);
    if (b_pct < 0.0 || b_pct > 20.0) {
        MessageBox(hwnd, "Bonus percentage must be between 0 and 20!", "Error", MB_OK | MB_ICONERROR);
        return;
    }
    if (loan < 0.0) {
        MessageBox(hwnd, "Loan repayment must be >= 0!", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    aidx = find_att(id, month);
    if (aidx != -1) {
        absent = att[aidx].absent;
        ot = att[aidx].overtime;
    }

    p.empid = id;
    strcpy(p.month, month);
    p.basic = emp[idx].salary;
    p.housing = p.basic * 0.15;
    p.transport = emp[idx].transport;
    p.medical = emp[idx].medical;
    p.bonus_pct = b_pct;
    p.bonus = p.basic * (b_pct / 100.0);
    p.overtime_pay = ot * (p.basic / 176.0) * 1.5;
    p.gross = p.basic + p.housing + p.transport + p.medical + p.bonus + p.overtime_pay;

    p.tax = caltax(p.gross);
    p.rssb = p.basic * 0.03;
    p.absentded = absent * (p.basic / 22.0);
    p.loan = loan;
    p.totalded = p.tax + p.rssb + p.absentded + p.loan;

    if (p.totalded > p.gross) {
        MessageBox(hwnd, "Total deductions exceed gross salary! Not saved.", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    p.net = p.gross - p.totalded;
    pay[paycount++] = p;
    add_history(id, month, "Calculate Salary", "Calculated net salary");
    savedata();

    sprintf(msg,
            "Employee: %s (%d) | Month: %s\n"
            "Basic: %.2f | Housing: %.2f | Transport: %.2f | Medical: %.2f\n"
            "Bonus (%.1f%%): %.2f | Overtime: %.2f\n"
            "GROSS SALARY: %.2f\n"
            "-------------------------------------\n"
            "Tax: %.2f | RSSB (3%%): %.2f | Absence: %.2f | Loan: %.2f\n"
            "TOTAL DEDUCTIONS: %.2f\n"
            "NET SALARY: %.2f",
            emp[idx].name, id, month, p.basic, p.housing, p.transport, p.medical,
            p.bonus_pct, p.bonus, p.overtime_pay, p.gross, p.tax, p.rssb,
            p.absentded, p.loan, p.totalded, p.net);
    MessageBox(hwnd, msg, "Salary Calculation", MB_OK | MB_ICONINFORMATION);
}

static void generate_payslip(HWND hwnd) {
    char bid[20], month[15], slip[900], fname[60];
    int id, idx, pidx;
    FILE *f;

    GetWindowText(hid, bid, 20);
    GetWindowText(hmonth, month, 15);
    id = atoi(bid);
    idx = findemp(id);
    pidx = find_pay(id, month);

    if (idx == -1 || pidx == -1) {
        MessageBox(hwnd, "Calculate salary first before generating payslip!", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    sprintf(slip,
            "=============== PAYSLIP ===============\n"
            "ID: %d | Name: %s\n"
            "Dept: %s | Title: %s | Month: %s\n"
            "Bank: %s\n"
            "---------------------------------------\n"
            "Basic: %.2f | Housing: %.2f\n"
            "Transport: %.2f | Medical: %.2f\n"
            "Bonus: %.2f | Overtime: %.2f\n"
            "GROSS SALARY: %.2f\n"
            "---------------------------------------\n"
            "Tax: %.2f | RSSB: %.2f\n"
            "Absence Ded.: %.2f | Loan: %.2f\n"
            "TOTAL DEDUCTIONS: %.2f\n"
            "=======================================\n"
            "NET SALARY: %.2f",
            id, emp[idx].name, emp[idx].dept, emp[idx].title, month, emp[idx].bank,
            pay[pidx].basic, pay[pidx].housing, pay[pidx].transport, pay[pidx].medical,
            pay[pidx].bonus, pay[pidx].overtime_pay, pay[pidx].gross,
            pay[pidx].tax, pay[pidx].rssb, pay[pidx].absentded, pay[pidx].loan,
            pay[pidx].totalded, pay[pidx].net);

    sprintf(fname, "payslip_%d_%s.txt", id, month);
    f = fopen(fname, "w");
    if (f != NULL) {
        fprintf(f, "%s\n", slip);
        fclose(f);
    }
    add_history(id, month, "Payslip", fname);
    savedata();
    MessageBox(hwnd, slip, "Employee Payslip", MB_OK | MB_ICONINFORMATION);
}

static void update_employee(HWND hwnd) {
    char bid[20], bsal[20], btr[20], bmed[20], m_now[15], note[140];
    char new_name[60], new_nid[25], new_date[20], new_bank[25];
    int idx;
    double old_sal, new_sal;

    GetWindowText(hid, bid, 20);
    idx = findemp(atoi(bid));
    if (idx == -1) {
        MessageBox(hwnd, "Employee ID not found! Click an employee in 'View Employees' first.", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    GetWindowText(hsal, bsal, 20);
    new_sal = atof(bsal);
    if (new_sal <= 0.0) {
        MessageBox(hwnd, "Salary must be greater than 0!", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    GetWindowText(hname, new_name, 60);
    GetWindowText(hnid, new_nid, 25);
    GetWindowText(hdate, new_date, 20);
    GetWindowText(hbank, new_bank, 25);

    if (strlen(new_name) > 0) strcpy(emp[idx].name, new_name);
    if (strlen(new_nid) > 0) {
        int dup = findemp_nid(new_nid);
        if (dup != -1 && dup != idx) {
            MessageBox(hwnd, "Another employee already uses that National ID!", "Error", MB_OK | MB_ICONERROR);
            return;
        }
        strcpy(emp[idx].nationalid, new_nid);
    }
    if (strlen(new_date) > 0) {
        if (!is_valid_date(new_date)) {
            MessageBox(hwnd, "Invalid or future join date (use DD-MM-YYYY)!", "Error", MB_OK | MB_ICONERROR);
            return;
        }
        strcpy(emp[idx].joindate, new_date);
    }
    if (strlen(new_bank) > 0) strcpy(emp[idx].bank, new_bank);

    GetWindowText(htrasn, btr, 20);
    GetWindowText(hmed, bmed, 20);
    if (strlen(btr) > 0 && atof(btr) >= 0.0) emp[idx].transport = atof(btr);
    if (strlen(bmed) > 0 && atof(bmed) >= 0.0) emp[idx].medical = atof(bmed);

    old_sal = emp[idx].salary;
    GetWindowText(hdept, emp[idx].dept, 25);
    GetWindowText(htitle, emp[idx].title, 30);
    GetWindowText(htype, emp[idx].type, 25);
    GetWindowText(hstatus, emp[idx].status, 20);
    GetWindowText(hmonth, m_now, 15);
    emp[idx].salary = new_sal;

    if (old_sal != new_sal) {
        sprintf(note, "Updated %s | Salary %.2f -> %.2f", emp[idx].name, old_sal, new_sal);
        add_history(emp[idx].id, is_valid_month(m_now) ? m_now : "12-2026", "Salary Change", note);
    } else {
        sprintf(note, "Updated profile for %s", emp[idx].name);
        add_history(emp[idx].id, is_valid_month(m_now) ? m_now : "12-2026", "Update", note);
    }

    savedata();
    if (hPopupWnd && IsWindow(hPopupWnd)) populate_popup_listview();
    MessageBox(hwnd, "Employee updated and saved!", "Success", MB_OK | MB_ICONINFORMATION);
}

static void terminate_employee(HWND hwnd) {
    char bid[20], m_now[15], ask[180];
    int idx;

    GetWindowText(hid, bid, 20);
    GetWindowText(hmonth, m_now, 15);
    idx = findemp(atoi(bid));
    if (idx == -1) {
        MessageBox(hwnd, "Employee ID not found!", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    sprintf(ask, "Mark %s (ID %d) as Terminated?", emp[idx].name, emp[idx].id);
    if (MessageBox(hwnd, ask, "Confirm Termination", MB_YESNO | MB_ICONQUESTION) == IDYES) {
        strcpy(emp[idx].status, "Terminated");
        SendMessage(hstatus, CB_SELECTSTRING, (WPARAM)-1, (LPARAM)"Terminated");
        add_history(emp[idx].id, is_valid_month(m_now) ? m_now : "12-2026", "Termination", emp[idx].name);
        savedata();
        if (hPopupWnd && IsWindow(hPopupWnd)) populate_popup_listview();
        MessageBox(hwnd, "Employee marked Terminated (grey in list) and excluded from payroll.", "Done", MB_OK | MB_ICONINFORMATION);
    }
}

static void open_monthly_report_popup(HWND hwnd) {
    char month[15], rep_buf[16384], fname[128];
    GetWindowText(hmonth, month, 15);
    build_report_text(month, rep_buf, sizeof(rep_buf), fname, sizeof(fname));
    add_history(0, is_valid_month(month) ? month : "12-2026", "Monthly Report", "Opened report popup");
    savedata();
    show_output_popup(hwnd, 1, "Monthly Report Viewer", rep_buf, fname);
}

static void create_controls(HWND hwnd) {
    int y = 38, dy = 30;
    const char *depts[5] = {"Finance", "IT", "Sales", "Operations", "HR"};
    const char *types[3] = {"Permanent", "Contract", "Intern"};
    const char *stats[3] = {"Active", "On Leave", "Terminated"};
    int i;

    CreateWindow("STATIC", "EMPLOYEE PAYROLL MANAGEMENT SYSTEM (INPUT & ACTIONS DASHBOARD)",
                 WS_VISIBLE | WS_CHILD | SS_CENTER, 15, 8, 790, 22, hwnd, NULL, NULL, NULL);

    CreateWindow("STATIC", "Employee ID:", WS_VISIBLE | WS_CHILD, 15, y, 135, 20, hwnd, NULL, NULL, NULL);
    hid = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, 155, y - 2, 180, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Full Name:", WS_VISIBLE | WS_CHILD, 15, y, 135, 20, hwnd, NULL, NULL, NULL);
    hname = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER, 155, y - 2, 180, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "National ID:", WS_VISIBLE | WS_CHILD, 15, y, 135, 20, hwnd, NULL, NULL, NULL);
    hnid = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER, 155, y - 2, 180, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Department:", WS_VISIBLE | WS_CHILD, 15, y, 135, 20, hwnd, NULL, NULL, NULL);
    hdept = CreateWindow("COMBOBOX", "", WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
                         155, y - 2, 180, 130, hwnd, NULL, NULL, NULL);
    for (i = 0; i < 5; i++) SendMessage(hdept, CB_ADDSTRING, 0, (LPARAM)depts[i]);
    SendMessage(hdept, CB_SETCURSEL, 1, 0);

    y += dy;
    CreateWindow("STATIC", "Job Title:", WS_VISIBLE | WS_CHILD, 15, y, 135, 20, hwnd, NULL, NULL, NULL);
    htitle = CreateWindow("EDIT", "Developer", WS_VISIBLE | WS_CHILD | WS_BORDER, 155, y - 2, 180, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Emp Type:", WS_VISIBLE | WS_CHILD, 15, y, 135, 20, hwnd, NULL, NULL, NULL);
    htype = CreateWindow("COMBOBOX", "", WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
                         155, y - 2, 180, 110, hwnd, NULL, NULL, NULL);
    for (i = 0; i < 3; i++) SendMessage(htype, CB_ADDSTRING, 0, (LPARAM)types[i]);
    SendMessage(htype, CB_SETCURSEL, 0, 0);

    y += dy;
    CreateWindow("STATIC", "Joining (DD-MM-YYYY):", WS_VISIBLE | WS_CHILD, 15, y, 135, 20, hwnd, NULL, NULL, NULL);
    hdate = CreateWindow("EDIT", "01-12-2026", WS_VISIBLE | WS_CHILD | WS_BORDER, 155, y - 2, 180, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Bank Account:", WS_VISIBLE | WS_CHILD, 15, y, 135, 20, hwnd, NULL, NULL, NULL);
    hbank = CreateWindow("EDIT", "400011223344", WS_VISIBLE | WS_CHILD | WS_BORDER, 155, y - 2, 180, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Basic Salary:", WS_VISIBLE | WS_CHILD, 15, y, 135, 20, hwnd, NULL, NULL, NULL);
    hsal = CreateWindow("EDIT", "300000", WS_VISIBLE | WS_CHILD | WS_BORDER, 155, y - 2, 180, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Status:", WS_VISIBLE | WS_CHILD, 15, y, 135, 20, hwnd, NULL, NULL, NULL);
    hstatus = CreateWindow("COMBOBOX", "", WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
                           155, y - 2, 180, 110, hwnd, NULL, NULL, NULL);
    for (i = 0; i < 3; i++) SendMessage(hstatus, CB_ADDSTRING, 0, (LPARAM)stats[i]);
    SendMessage(hstatus, CB_SETCURSEL, 0, 0);

    y = 38;
    CreateWindow("STATIC", "Pay Month (MM-YYYY):", WS_VISIBLE | WS_CHILD, 365, y, 145, 20, hwnd, NULL, NULL, NULL);
    hmonth = CreateWindow("EDIT", "12-2026", WS_VISIBLE | WS_CHILD | WS_BORDER, 515, y - 2, 165, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Days Worked (<=22):", WS_VISIBLE | WS_CHILD, 365, y, 145, 20, hwnd, NULL, NULL, NULL);
    hworkrd = CreateWindow("EDIT", "22", WS_VISIBLE | WS_CHILD | WS_BORDER, 515, y - 2, 165, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Days Absent:", WS_VISIBLE | WS_CHILD, 365, y, 145, 20, hwnd, NULL, NULL, NULL);
    habsent = CreateWindow("EDIT", "0", WS_VISIBLE | WS_CHILD | WS_BORDER, 515, y - 2, 165, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Overtime Hrs (0-60):", WS_VISIBLE | WS_CHILD, 365, y, 145, 20, hwnd, NULL, NULL, NULL);
    hot = CreateWindow("EDIT", "0", WS_VISIBLE | WS_CHILD | WS_BORDER, 515, y - 2, 165, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Transport Allow.:", WS_VISIBLE | WS_CHILD, 365, y, 145, 20, hwnd, NULL, NULL, NULL);
    htrasn = CreateWindow("EDIT", "15000", WS_VISIBLE | WS_CHILD | WS_BORDER, 515, y - 2, 165, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Medical Allow.:", WS_VISIBLE | WS_CHILD, 365, y, 145, 20, hwnd, NULL, NULL, NULL);
    hmed = CreateWindow("EDIT", "10000", WS_VISIBLE | WS_CHILD | WS_BORDER, 515, y - 2, 165, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Bonus % (0-20):", WS_VISIBLE | WS_CHILD, 365, y, 145, 20, hwnd, NULL, NULL, NULL);
    hbonus = CreateWindow("EDIT", "0", WS_VISIBLE | WS_CHILD | WS_BORDER, 515, y - 2, 165, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "Loan Deduction:", WS_VISIBLE | WS_CHILD, 365, y, 145, 20, hwnd, NULL, NULL, NULL);
    hloan = CreateWindow("EDIT", "0", WS_VISIBLE | WS_CHILD | WS_BORDER, 515, y - 2, 165, 22, hwnd, NULL, NULL, NULL);

    y += dy;
    CreateWindow("STATIC", "History Filter (ID/Month):", WS_VISIBLE | WS_CHILD, 365, y, 145, 20, hwnd, NULL, NULL, NULL);
    hfilter = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER, 515, y - 2, 165, 22, hwnd, NULL, NULL, NULL);

    CreateWindow("BUTTON", "Add Employee", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                 15, 350, 145, 30, hwnd, (HMENU)BTN_ADD, NULL, NULL);
    CreateWindow("BUTTON", "Save Attendance", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                 170, 350, 145, 30, hwnd, (HMENU)BTN_ATT, NULL, NULL);
    CreateWindow("BUTTON", "Save Allowances", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                 325, 350, 145, 30, hwnd, (HMENU)BTN_ALLOW, NULL, NULL);
    CreateWindow("BUTTON", "Calculate Salary", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                 480, 350, 145, 30, hwnd, (HMENU)BTN_CALC, NULL, NULL);
    CreateWindow("BUTTON", "Generate Payslip", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                 635, 350, 160, 30, hwnd, (HMENU)BTN_SLIP, NULL, NULL);

    CreateWindow("BUTTON", "Update Employee", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                 15, 390, 145, 30, hwnd, (HMENU)BTN_UPDATE, NULL, NULL);
    CreateWindow("BUTTON", "Terminate Emp.", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                 170, 390, 145, 30, hwnd, (HMENU)BTN_TERM, NULL, NULL);
    CreateWindow("BUTTON", "Deductions Popup", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                 325, 390, 145, 30, hwnd, (HMENU)BTN_DED, NULL, NULL);
    CreateWindow("BUTTON", "History Popup", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                 480, 390, 145, 30, hwnd, (HMENU)BTN_HIST, NULL, NULL);
    CreateWindow("BUTTON", "Generate Report", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                 635, 390, 160, 30, hwnd, (HMENU)BTN_REPORT, NULL, NULL);

    CreateWindow("BUTTON", "View Employees", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                 15, 430, 145, 28, hwnd, (HMENU)BTN_VIEW_EMP, NULL, NULL);
    CreateWindow("BUTTON", "View Attendance", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                 170, 430, 145, 28, hwnd, (HMENU)BTN_VIEW_ATT, NULL, NULL);
    CreateWindow("BUTTON", "Clear Inputs", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                 325, 430, 145, 28, hwnd, (HMENU)BTN_CLEAR, NULL, NULL);
}

LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            create_controls(hwnd);
            return 0;

        case WM_COMMAND: {
            char buf[16384], month[15], id_txt[20], flt[40];
            GetWindowText(hmonth, month, 15);
            GetWindowText(hid, id_txt, 20);
            GetWindowText(hfilter, flt, 40);

            switch (LOWORD(wParam)) {
                case BTN_ADD:
                    addemployee(hwnd);
                    break;
                case BTN_ATT:
                    save_attendance(hwnd);
                    break;
                case BTN_ALLOW:
                    save_allowances(hwnd);
                    break;
                case BTN_CALC:
                    calculate_salary(hwnd);
                    break;
                case BTN_SLIP:
                    generate_payslip(hwnd);
                    break;
                case BTN_UPDATE:
                    update_employee(hwnd);
                    break;
                case BTN_TERM:
                    terminate_employee(hwnd);
                    break;
                case BTN_REPORT:
                    open_monthly_report_popup(hwnd);
                    break;
                case BTN_DED:
                    build_deductions_text(atoi(id_txt), month, buf, sizeof(buf));
                    show_output_popup(hwnd, 4, "Deductions Breakdown", buf, "deductions.txt");
                    break;
                case BTN_HIST:
                    build_history_text(flt, buf, sizeof(buf));
                    show_output_popup(hwnd, 5, "Audit History Viewer", buf, "audit_history.txt");
                    break;
                case BTN_VIEW_EMP:
                    show_output_popup(hwnd, 2, "Employees (Grey=Terminated, Blue=Intern, Red=<100k)", "", "employees_list.txt");
                    break;
                case BTN_VIEW_ATT:
                    show_output_popup(hwnd, 3, "Attendance Log Viewer", "", "attendance.txt");
                    break;
                case BTN_CLEAR:
                    clear_inputs();
                    break;
            }
            return 0;
        }

        case WM_DESTROY:
            savedata();
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASS wc;
    MSG msg;

    (void)hPrevInstance;
    (void)lpCmdLine;

    g_hInst = hInstance;
    InitCommonControls();
    loaddata();

    ZeroMemory(&wc, sizeof(wc));
    wc.lpfnWndProc = MainWndProc;
    wc.hInstance = hInstance;
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = "EmployeePayrollMainClass";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    if (!RegisterClass(&wc)) {
        MessageBox(NULL, "Failed to register main window class!", "Error", MB_OK | MB_ICONERROR);
        return 1;
    }

    hMainWnd = CreateWindow(
        "EmployeePayrollMainClass",
        "Employee Payroll Management System",
        WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 825, 515,
        NULL, NULL, hInstance, NULL
    );

    if (!hMainWnd) {
        MessageBox(NULL, "Failed to create main window!", "Error", MB_OK | MB_ICONERROR);
        return 1;
    }

    ShowWindow(hMainWnd, nCmdShow);
    UpdateWindow(hMainWnd);

    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}