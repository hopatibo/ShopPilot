// ChooseShopDesign.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "ChooseShopDesign.h"
#include ".\chooseshopdesign.h"


// CChooseShopDesign-Dialogfeld

IMPLEMENT_DYNAMIC(CChooseShopDesign, CDialog)
CChooseShopDesign::CChooseShopDesign(CWnd* pParent /*=NULL*/)
	: CDialog(CChooseShopDesign::IDD, pParent)
{
	//Laden der Bilder für die 6 verschiedenen Designs
	bitLayout1.LoadBitmap(IDB_LAYOUT_THUMB1); 
	bitLayout2.LoadBitmap(IDB_LAYOUT_THUMB2);
	bitLayout3.LoadBitmap(IDB_LAYOUT_THUMB3);
	bitLayout4.LoadBitmap(IDB_LAYOUT_THUMB4);
	bitLayout5.LoadBitmap(IDB_LAYOUT_THUMB5);
	bitLayout6.LoadBitmap(IDB_LAYOUT_THUMB6);
	selected_design = 0;
}

CChooseShopDesign::~CChooseShopDesign()
{
}

void CChooseShopDesign::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CChooseShopDesign, CDialog)
	ON_STN_CLICKED(IDC_LAY1, OnStnClickedLay1)
	ON_BN_CLICKED(IDC_RADIO1, OnBnClickedRadio1)
	ON_BN_CLICKED(IDC_RADIO6, OnBnClickedRadio6)
	ON_BN_CLICKED(IDC_RADIO7, OnBnClickedRadio7)
	ON_BN_CLICKED(IDC_RADIO2, OnBnClickedRadio2)
	ON_BN_CLICKED(IDC_RADIO4, OnBnClickedRadio4)
	ON_BN_CLICKED(IDC_RADIO8, OnBnClickedRadio8)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()


// CChooseShopDesign-Meldungshandler

BOOL CChooseShopDesign::OnInitDialog()
{
	CDialog::OnInitDialog();
	
	CStatic* pStat1 = (CStatic*)this->GetDlgItem(IDC_LAY1);
	CStatic* pStat2 = (CStatic*)this->GetDlgItem(IDC_LAY2);
	CStatic* pStat3 = (CStatic*)this->GetDlgItem(IDC_LAY3);
	CStatic* pStat4 = (CStatic*)this->GetDlgItem(IDC_LAY4);
	CStatic* pStat5 = (CStatic*)this->GetDlgItem(IDC_LAY5);
	CStatic* pStat6 = (CStatic*)this->GetDlgItem(IDC_LAY6);
	pStat1->SetBitmap((HBITMAP)bitLayout1);
	pStat2->SetBitmap((HBITMAP)bitLayout2);
	pStat3->SetBitmap((HBITMAP)bitLayout3);
	pStat4->SetBitmap((HBITMAP)bitLayout4);
	pStat5->SetBitmap((HBITMAP)bitLayout5);
	pStat6->SetBitmap((HBITMAP)bitLayout6);
	OnBnClickedRadio1();
	((CButton*)GetDlgItem(IDC_RADIO1))->SetCheck(1);
	UpdateData(FALSE);
	


	// TODO:  hier zusätzliche Initialisierung hinzufügen.

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CChooseShopDesign::OnStnClickedLay1()
{

}

void CChooseShopDesign::OnBnClickedRadio1()
{
	selected_design = 1;
}

void CChooseShopDesign::OnBnClickedRadio6()
{
	selected_design = 2;
}

void CChooseShopDesign::OnBnClickedRadio7()
{
	selected_design = 3;
}

void CChooseShopDesign::OnBnClickedRadio2()
{
	selected_design = 4;
}

void CChooseShopDesign::OnBnClickedRadio4()
{
	selected_design = 5;
}

void CChooseShopDesign::OnBnClickedRadio8()
{
	selected_design = 6;
}
void CChooseShopDesign::OnBnClickedOk()
{

	OnOK();
}
