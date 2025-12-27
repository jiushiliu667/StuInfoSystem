
// StuInfoSystemDlg.h: 头文件


#pragma once


#include "SQLInterface.h"
#include "StuInfo.h"

// CStuInfoSystemDlg 对话框
class CStuInfoSystemDlg : public CDialogEx
{
// 构造
public:
	CStuInfoSystemDlg(CWnd* pParent = nullptr);	// 标准构造函数

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_STUINFOSYSTEM_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持


// 实现
protected:
	HICON m_hIcon;

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	SQLInterface SQL;
	vector<StuInfo> Info;
	afx_msg void OnLvnItemchangedList1(NMHDR* pNMHDR, LRESULT* pResult);
	CListCtrl m_list;
	afx_msg void OnBnClickedBtnImport();
	afx_msg void OnBnClickedBtnAdd();
	void UpdateList();
	afx_msg void OnBnClickedBtnDel();
	afx_msg void OnBnClickedBtnUpdate();
	afx_msg void OnBnClickedBtnSelect();
	CComboBox m_class;
	CComboBox m_subject;
	double m_max;
	double m_min;
	afx_msg void OnBnClickedBtnCal();
	CString m_aver;
	CString m_passrate;
	afx_msg void OnCbnSelchangeCombo3();
	CComboBox m_rule1;
	CComboBox m_rule2;
	static bool flag;
	afx_msg void OnCbnSelchangeCombo4();
	static bool cmp_class(StuInfo a, StuInfo b);
	static bool cmp_score1(StuInfo a, StuInfo b);
	static bool cmp_score2(StuInfo a, StuInfo b);
	static bool cmp_score3(StuInfo a, StuInfo b);
	afx_msg void OnBnClickedBtnExit();
};
