// SelectDlg.cpp: 实现文件
//

#include "pch.h"
#include "StuInfoSystem.h"
#include "afxdialogex.h"
#include "SelectDlg.h"


// SelectDlg 对话框

IMPLEMENT_DYNAMIC(SelectDlg, CDialogEx)

SelectDlg::SelectDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_SelectDlg, pParent)
	, m_name(_T(""))
{

}

SelectDlg::~SelectDlg()
{
}

void SelectDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, m_name);
}


BEGIN_MESSAGE_MAP(SelectDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &SelectDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// SelectDlg 消息处理程序


void SelectDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData(TRUE);
	if (m_name == TEXT("")) {
		MessageBox(TEXT("您的输入为空！"), TEXT("提示"));
		return;
	}

	CDialogEx::OnOK();
}
