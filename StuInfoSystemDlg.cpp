
// StuInfoSystemDlg.cpp: 实现文件
//

#include "pch.h"
#include "framework.h"
#include "StuInfoSystem.h"
#include "StuInfoSystemDlg.h"
#include "afxdialogex.h"
#include "InfoDlg.h"
#include "SelectDlg.h"
#include "algorithm"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

// 实现
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CStuInfoSystemDlg 对话框



CStuInfoSystemDlg::CStuInfoSystemDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_STUINFOSYSTEM_DIALOG, pParent)
	, m_max(0)
	, m_min(0)
	, m_aver(_T("0"))
	, m_passrate(_T("0"))
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CStuInfoSystemDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_list);
	DDX_Control(pDX, IDC_COMBO1, m_class);
	DDX_Control(pDX, IDC_COMBO2, m_subject);
	//  DDX_Text(pDX, IDC_EDIT1, m_aver);
	DDX_Text(pDX, IDC_EDIT2, m_max);
	DDX_Text(pDX, IDC_EDIT3, m_min);
	//  DDX_Text(pDX, IDC_EDIT4, m_passrate);
	DDX_Text(pDX, IDC_EDIT1, m_aver);
	DDX_Text(pDX, IDC_EDIT4, m_passrate);
	//  DDX_Control(pDX, IDC_COMBO3, m_rule);
	DDX_Control(pDX, IDC_COMBO3, m_rule1);
	DDX_Control(pDX, IDC_COMBO4, m_rule2);
}

BEGIN_MESSAGE_MAP(CStuInfoSystemDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST1, &CStuInfoSystemDlg::OnLvnItemchangedList1)
	ON_BN_CLICKED(IDC_BTN_Import, &CStuInfoSystemDlg::OnBnClickedBtnImport)
	ON_BN_CLICKED(IDC_BTN_ADD, &CStuInfoSystemDlg::OnBnClickedBtnAdd)
	ON_BN_CLICKED(IDC_BTN_DEL, &CStuInfoSystemDlg::OnBnClickedBtnDel)
	ON_BN_CLICKED(IDC_BTN_UPDATE, &CStuInfoSystemDlg::OnBnClickedBtnUpdate)
	ON_BN_CLICKED(IDC_BTN_SELECT, &CStuInfoSystemDlg::OnBnClickedBtnSelect)
	ON_BN_CLICKED(IDC_BTN_CAL, &CStuInfoSystemDlg::OnBnClickedBtnCal)
	ON_CBN_SELCHANGE(IDC_COMBO3, &CStuInfoSystemDlg::OnCbnSelchangeCombo3)
	ON_CBN_SELCHANGE(IDC_COMBO4, &CStuInfoSystemDlg::OnCbnSelchangeCombo4)
	ON_BN_CLICKED(IDC_BTN_EXIT, &CStuInfoSystemDlg::OnBnClickedBtnExit)
END_MESSAGE_MAP()


// CStuInfoSystemDlg 消息处理程序

BOOL CStuInfoSystemDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 将“关于...”菜单项添加到系统菜单中。

	// IDM_ABOUTBOX 必须在系统命令范围内。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标

	// TODO: 在此添加额外的初始化代码

	m_list.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);//设置列表控件为整行选中和网格线
	m_list.InsertColumn(0, _T("姓名"), LVCFMT_LEFT, 85);
	m_list.InsertColumn(1, _T("性别"), LVCFMT_LEFT, 85);
	m_list.InsertColumn(2, _T("班级"), LVCFMT_LEFT, 85);
	m_list.InsertColumn(3, _T("语文"), LVCFMT_LEFT, 85);
	m_list.InsertColumn(4, _T("数学"), LVCFMT_LEFT, 85);
	m_list.InsertColumn(5, _T("英语"), LVCFMT_LEFT, 85);

	m_class.AddString(TEXT("1班"));
	m_class.AddString(TEXT("2班"));
	m_class.AddString(TEXT("3班"));
	m_class.AddString(TEXT("全部"));
	m_class.SetCurSel(3);

	m_subject.AddString(TEXT("语文"));
	m_subject.AddString(TEXT("数学"));
	m_subject.AddString(TEXT("英语"));
	m_subject.SetCurSel(0);

	m_rule1.AddString(TEXT("班级"));
	m_rule1.AddString(TEXT("语文"));
	m_rule1.AddString(TEXT("数学"));
	m_rule1.AddString(TEXT("英语"));
	m_rule1.SetCurSel(0);

	m_rule2.AddString(TEXT("升序"));
	m_rule2.AddString(TEXT("降序"));
	m_rule2.SetCurSel(0);

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

bool CStuInfoSystemDlg::flag = false;

void CStuInfoSystemDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CStuInfoSystemDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CStuInfoSystemDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



void CStuInfoSystemDlg::OnLvnItemchangedList1(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
}

void CStuInfoSystemDlg::OnBnClickedBtnImport()
{
	// TODO: 在此添加控件通知处理程序代码

	if (SQL.Connect_MySQL()) {
		Info = SQL.Get_All_Info();
		UpdateList();
		return;
	}
	else {
		return;
	}
}

void CStuInfoSystemDlg::OnBnClickedBtnAdd()
{
	// TODO: 在此添加控件通知处理程序代码
	
	InfoDlg dlg;
	if (dlg.DoModal() == IDOK) {
		if (SQL.Add_Info(StuInfo(dlg.m_name.GetBuffer(), dlg.m_sex.GetBuffer(), dlg.m_class_, dlg.m_score1, dlg.m_score2, dlg.m_score3))) {
			MessageBox(TEXT("添加成功！"), TEXT("提示"));
			Info.push_back(StuInfo(dlg.m_name.GetBuffer(), dlg.m_sex.GetBuffer(), dlg.m_class_, dlg.m_score1, dlg.m_score2, dlg.m_score3));
			UpdateList();
		}
	}
}

void CStuInfoSystemDlg::UpdateList()
{
	m_list.DeleteAllItems();
	CString str;
	for (int i = 0; i < Info.size(); i++) {
		m_list.InsertItem(i, CString(Info[i].m_name.c_str()));//插入第一列数据
		m_list.SetItemText(i, 1, CString(Info[i].m_sex.c_str()));//设置第二列数据
		m_list.SetItemText(i, 2, CString(to_string(Info[i].m_class_).c_str()));//设置第三列数据
		str.Format(TEXT("%.1lf"), Info[i].m_score1);
		m_list.SetItemText(i, 3, str);//设置第四列数据
		str.Format(TEXT("%.1lf"), Info[i].m_score2);
		m_list.SetItemText(i, 4, str);
		str.Format(TEXT("%.1lf"), Info[i].m_score3);
		m_list.SetItemText(i, 5, str);
	}
	return;
}

void CStuInfoSystemDlg::OnBnClickedBtnDel()
{
	// TODO: 在此添加控件通知处理程序代码
	
	int nIndex = m_list.GetSelectionMark();
	if (nIndex == -1) {
		MessageBox(TEXT("请先选择要删除的学生信息！"), TEXT("提示"));
		return;
	}
	else {
		UINT i;
		i = MessageBox(TEXT("确定要删除该学生信息吗？"), TEXT("提示"), MB_YESNO | MB_ICONQUESTION);
		if (i == IDYES) {
			if (SQL.Del_Info(Info[nIndex])) {
				MessageBox(TEXT("删除成功！"), TEXT("提示"));
				Info.erase(Info.begin() + nIndex);
				UpdateList();
			}
			else {
				MessageBox(TEXT("删除失败！"), TEXT("错误"));
			}
		}
	}
}

void CStuInfoSystemDlg::OnBnClickedBtnUpdate()
{
	// TODO: 在此添加控件通知处理程序代码
	int nIndex = m_list.GetSelectionMark();
	if (nIndex == -1) {
		MessageBox(TEXT("请先选择要修改的数据！"), TEXT("提示"));
		return;
	}
	else {
		InfoDlg dlg;
		dlg.m_name = CString(Info[nIndex].m_name.c_str());
		dlg.m_sex = CString(Info[nIndex].m_sex.c_str());
		dlg.m_class_ = Info[nIndex].m_class_;
		dlg.m_score1 = Info[nIndex].m_score1;
		dlg.m_score2 = Info[nIndex].m_score2;
		dlg.m_score3 = Info[nIndex].m_score3;
		if (dlg.DoModal() == IDOK) {
			if (SQL.Update_Info(Info[nIndex], StuInfo(dlg.m_name.GetBuffer(), dlg.m_sex.GetBuffer(), dlg.m_class_, dlg.m_score1, dlg.m_score2, dlg.m_score3))) {
				MessageBox(TEXT("修改成功！"), TEXT("提示"));
				Info[nIndex] = StuInfo(dlg.m_name.GetBuffer(), dlg.m_sex.GetBuffer(), dlg.m_class_, dlg.m_score1, dlg.m_score2, dlg.m_score3);
				UpdateList();
			}
			else {
				MessageBox(TEXT("修改失败！"), TEXT("错误"));
			}
		}
		
	}
}

void CStuInfoSystemDlg::OnBnClickedBtnSelect()
{
	// TODO: 在此添加控件通知处理程序代码
	SelectDlg dlg;
	if (dlg.DoModal() == IDOK) {
		vector<StuInfo> result = SQL.Select_Info(dlg.m_name);

		if (result.empty()) {
			MessageBox(TEXT("查无此人！"), TEXT("提示"));
			return;
		}
		m_list.DeleteAllItems();
		CString str;
		for (int i = 0; i < result.size(); i++) {
			m_list.InsertItem(i, CString(result[i].m_name.c_str()));//插入第一列数据
			m_list.SetItemText(i, 1, CString(result[i].m_sex.c_str()));//设置第二列数据
			m_list.SetItemText(i, 2, CString(to_string(result[i].m_class_).c_str()));//设置第三列数据
			str.Format(TEXT("%.1lf"), result[i].m_score1);
			m_list.SetItemText(i, 3, str);//设置第四列数据
			str.Format(TEXT("%.1lf"), result[i].m_score2);
			m_list.SetItemText(i, 4, str);
			str.Format(TEXT("%.1lf"), result[i].m_score3);
			m_list.SetItemText(i, 5, str);
		}
	}
}

void CStuInfoSystemDlg::OnBnClickedBtnCal()
{
	// TODO: 在此添加控件通知处理程序代码
	int num = 0;
	double sum = 0;
	double aver = 0;
	double max = -1;
	double min = 101;
	int pass = 0;
	int total = 0;

	int current_class = m_class.GetCurSel();
	int current_subject = m_subject.GetCurSel();

	vector<double> selected_scores;

	for (int i = 0; i < Info.size(); i++) {
		if (Info[i].m_class_ == current_class + 1 || current_class == 3) {
			switch (current_subject) {
			case 0:
				selected_scores.push_back(Info[i].m_score1);
				break;
			case 1:
				selected_scores.push_back(Info[i].m_score2);
				break;
			case 2:
				selected_scores.push_back(Info[i].m_score3);
				break;
			}
		}
	}

	for (int i = 0; i < selected_scores.size(); i++) {
		sum += selected_scores[i];
		max = max(selected_scores[i], max);
		min = min(selected_scores[i], min);
		if (selected_scores[i] >= 60) {
			pass++;
		}
	}
	num = selected_scores.size();

	m_aver.Format(TEXT("%.2lf"), sum / num);
	m_max = max;
	m_min = min;
	m_passrate.Format(TEXT("%.2lf"), (double)pass / num);
	UpdateData(FALSE);
}

bool CStuInfoSystemDlg::cmp_class(StuInfo a, StuInfo b) {
	if (flag == false) {
		return a.m_class_ < b.m_class_;
	}
	else {
		return a.m_class_ > b.m_class_;
	}
}

bool CStuInfoSystemDlg::cmp_score1(StuInfo a, StuInfo b) {
	if (flag == false) {
		return a.m_score1 < b.m_score1;
	}
	else {
		return a.m_score1 > b.m_score1;
	}
}

bool CStuInfoSystemDlg::cmp_score2(StuInfo a, StuInfo b) {
	if (flag == false) {
		return a.m_score2 < b.m_score2;
	}
	else {
		return a.m_score2 > b.m_score2;
	}
}

bool CStuInfoSystemDlg::cmp_score3(StuInfo a, StuInfo b) {
	if (flag == false) {
		return a.m_score3 < b.m_score3;
	}
	else {
		return a.m_score3 > b.m_score3;
	}
}

void CStuInfoSystemDlg::OnCbnSelchangeCombo3()
{
	// TODO: 在此添加控件通知处理程序代码
	int current_rule1 = m_rule1.GetCurSel();
	if (current_rule1 == 0) {
		sort(Info.begin(), Info.end(), cmp_class);
	}
	else if (current_rule1 == 1) {
		sort(Info.begin(), Info.end(), cmp_score1);
	}
	else if (current_rule1 == 2) {
		sort(Info.begin(), Info.end(), cmp_score2);
	}
	else if (current_rule1 == 3) {
		sort(Info.begin(), Info.end(), cmp_score3);
	}
	UpdateList();
}

void CStuInfoSystemDlg::OnCbnSelchangeCombo4()
{
	// TODO: 在此添加控件通知处理程序代码
	int current_rule2 = m_rule2.GetCurSel();
	if (current_rule2 == 0) {
		flag = false;//升序
	}
	else {
		flag = true;//倒序
	}
	int current_rule1 = m_rule1.GetCurSel();
	if (current_rule1 == 0) {
		sort(Info.begin(), Info.end(), cmp_class);
	}
	else if (current_rule1 == 1) {
		sort(Info.begin(), Info.end(), cmp_score1);
	}
	else if (current_rule1 == 2) {
		sort(Info.begin(), Info.end(), cmp_score2);
	}
	else if (current_rule1 == 3) {
		sort(Info.begin(), Info.end(), cmp_score3);
	}
	UpdateList();
}

void CStuInfoSystemDlg::OnBnClickedBtnExit()
{
	// TODO: 在此添加控件通知处理程序代码
	UINT i;
	i = MessageBox(TEXT("确定要退出吗？"), TEXT("提示"), MB_YESNO | MB_ICONQUESTION);
	if (i == IDYES) {
		SQL.Close_MySQL();
		exit(0);
	}
}
