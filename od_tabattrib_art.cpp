// od_tabattrib_art.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "od_tabselect.h"
#include "od_tabattrib_art.h"
#include "istooldoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


od_tabattrib_art::od_tabattrib_art(CStringList* col, od_selected_attrib *attrib, int max, CWnd* pParent /*=NULL*/)
	: CDialog(od_tabattrib_art::IDD, pParent)
{
	myattrib = attrib;		//für Rückgabeattribute

	//{{AFX_DATA_INIT(od_tabattrib_art)
	//}}AFX_DATA_INIT

	mycol = col;			//Liste der Attribute sichern
	maxattrib =max;
}


void od_tabattrib_art::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(od_tabattrib_art)
	DDX_Control(pDX, IDC_ATTRIBLIST, m_alist);
	DDX_Text(pDX, IDC_ATTRIB1, myattrib[0].name);
	DDX_Text(pDX, IDC_ATTRIB2, myattrib[1].name);
	DDX_Text(pDX, IDC_ATTRIB3, myattrib[2].name);
	DDX_Text(pDX, IDC_ATTRIB4, myattrib[3].name);
	DDX_Text(pDX, IDC_ATTRIB5, myattrib[4].name);
	DDX_Text(pDX, IDC_ATTRIB6, myattrib[5].name);
	DDX_Text(pDX, IDC_ATTRIB7, myattrib[6].name);
	DDX_Text(pDX, IDC_ATTRIB8, myattrib[7].name);
	DDX_Text(pDX, IDC_ATTRIB9, myattrib[8].name);
	DDX_Text(pDX, IDC_ATTRIB10, myattrib[9].name);
	DDX_Text(pDX, IDC_ATTRIB11, myattrib[10].name);
	DDX_Text(pDX, IDC_ATTRIB12, myattrib[11].name);
	DDX_Text(pDX, IDC_ATTRIB13, myattrib[12].name);
	DDX_Text(pDX, IDC_ATTRIB14, myattrib[13].name);
	DDX_Text(pDX, IDC_ATTRIB15, myattrib[14].name);
	DDX_Text(pDX, IDC_ATTRIB16, myattrib[15].name);
	DDX_Text(pDX, IDC_ATTRIB17, myattrib[16].name);
	DDX_Text(pDX, IDC_ATTRIB18, myattrib[17].name);
	DDX_Text(pDX, IDC_ATTRIB19, myattrib[18].name);
	DDX_Text(pDX, IDC_ATTRIB20, myattrib[19].name);
	DDX_Text(pDX, IDC_ATTRIB21, myattrib[20].name);
	DDX_Text(pDX, IDC_ATTRIB22, myattrib[21].name);
	DDX_Text(pDX, IDC_ATTRIB23, myattrib[22].name);
	DDX_Text(pDX, IDC_ATTRIB24, myattrib[23].name);
	DDX_Text(pDX, IDC_ATTRIB25, myattrib[24].name);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(od_tabattrib_art, CDialog)
	//{{AFX_MSG_MAP(od_tabattrib_art)
	ON_BN_CLICKED(IDC_PUTATRIB1, OnPutatrib1)
	ON_BN_CLICKED(IDC_PUTATRIB2, OnPutatrib2)
	ON_BN_CLICKED(IDC_PUTATRIB3, OnPutatrib3)
	ON_BN_CLICKED(IDC_PUTATRIB4, OnPutatrib4)
	ON_BN_CLICKED(IDC_PUTATRIB5, OnPutatrib5)
	ON_BN_CLICKED(IDC_PUTATRIB6, OnPutatrib6)
	ON_BN_CLICKED(IDC_PUTATRIB7, OnPutatrib7)
	ON_BN_CLICKED(IDC_PUTATRIB8, OnPutatrib8)
	ON_BN_CLICKED(IDC_PUTATRIB9, OnPutatrib9)
	ON_BN_CLICKED(IDC_PUTATRIB10, OnPutatrib10)
	ON_BN_CLICKED(IDC_PUTATRIB11, OnPutatrib11)
	ON_BN_CLICKED(IDC_PUTATRIB12, OnPutatrib12)
	ON_BN_CLICKED(IDC_PUTATRIB13, OnPutatrib13)
	ON_BN_CLICKED(IDC_PUTATRIB14, OnPutatrib14)
	ON_BN_CLICKED(IDC_PUTATRIB15, OnPutatrib15)
	ON_BN_CLICKED(IDC_PUTATRIB16, OnPutatrib16)
	ON_BN_CLICKED(IDC_PUTATRIB17, OnPutatrib17)
	ON_BN_CLICKED(IDC_PUTATRIB18, OnPutatrib18)
	ON_BN_CLICKED(IDC_PUTATRIB19, OnPutatrib19)
	ON_BN_CLICKED(IDC_PUTATRIB20, OnPutatrib20)
	ON_BN_CLICKED(IDC_PUTATRIB21, OnPutatrib21)
	ON_BN_CLICKED(IDC_PUTATRIB22, OnPutatrib22)
	ON_BN_CLICKED(IDC_PUTATRIB23, OnPutatrib23)
	ON_BN_CLICKED(IDC_PUTATRIB24, OnPutatrib24)
	ON_BN_CLICKED(IDC_PUTATRIB25, OnPutatrib25)

	ON_BN_CLICKED(IDC_DELATTRIB1, OnDelattrib1)
	ON_BN_CLICKED(IDC_DELATTRIB2, OnDelattrib2)
	ON_BN_CLICKED(IDC_DELATTRIB3, OnDelattrib3)
	ON_BN_CLICKED(IDC_DELATTRIB4, OnDelattrib4)
	ON_BN_CLICKED(IDC_DELATTRIB5, OnDelattrib5)
	ON_BN_CLICKED(IDC_DELATTRIB6, OnDelattrib6)
	ON_BN_CLICKED(IDC_DELATTRIB7, OnDelattrib7)
	ON_BN_CLICKED(IDC_DELATTRIB8, OnDelattrib8)
	ON_BN_CLICKED(IDC_DELATTRIB9, OnDelattrib9)
	ON_BN_CLICKED(IDC_DELATTRIB10, OnDelattrib10)
	ON_BN_CLICKED(IDC_DELATTRIB11, OnDelattrib11)
	ON_BN_CLICKED(IDC_DELATTRIB12, OnDelattrib12)
	ON_BN_CLICKED(IDC_DELATTRIB13, OnDelattrib13)
	ON_BN_CLICKED(IDC_DELATTRIB14, OnDelattrib14)
	ON_BN_CLICKED(IDC_DELATTRIB15, OnDelattrib15)
	ON_BN_CLICKED(IDC_DELATTRIB16, OnDelattrib16)
	ON_BN_CLICKED(IDC_DELATTRIB17, OnDelattrib17)
	ON_BN_CLICKED(IDC_DELATTRIB18, OnDelattrib18)
	ON_BN_CLICKED(IDC_DELATTRIB19, OnDelattrib19)
	ON_BN_CLICKED(IDC_DELATTRIB20, OnDelattrib20)
	ON_BN_CLICKED(IDC_DELATTRIB21, OnDelattrib21)
	ON_BN_CLICKED(IDC_DELATTRIB22, OnDelattrib22)
	ON_BN_CLICKED(IDC_DELATTRIB23, OnDelattrib23)
	ON_BN_CLICKED(IDC_DELATTRIB24, OnDelattrib24)
	ON_BN_CLICKED(IDC_DELATTRIB25, OnDelattrib25)

	
	ON_BN_CLICKED(IDC_EDITATTRIB0, OnEditattrib1)
	ON_BN_CLICKED(IDC_EDITATTRIB1, OnEditattrib2)
	ON_BN_CLICKED(IDC_EDITATTRIB2, OnEditattrib3)
	ON_BN_CLICKED(IDC_EDITATTRIB3, OnEditattrib4)
	ON_BN_CLICKED(IDC_EDITATTRIB4, OnEditattrib5)
	ON_BN_CLICKED(IDC_EDITATTRIB5, OnEditattrib6)
	ON_BN_CLICKED(IDC_EDITATTRIB6, OnEditattrib7)
	ON_BN_CLICKED(IDC_EDITATTRIB7, OnEditattrib8)
	ON_BN_CLICKED(IDC_EDITATTRIB8, OnEditattrib9)
	ON_BN_CLICKED(IDC_EDITATTRIB9, OnEditattrib10)
	ON_BN_CLICKED(IDC_EDITATTRIB10, OnEditattrib11)
	ON_BN_CLICKED(IDC_EDITATTRIB11, OnEditattrib12)
	ON_BN_CLICKED(IDC_EDITATTRIB12, OnEditattrib13)
	ON_BN_CLICKED(IDC_EDITATTRIB13, OnEditattrib14)
	ON_BN_CLICKED(IDC_EDITATTRIB14, OnEditattrib15)
	ON_BN_CLICKED(IDC_EDITATTRIB15, OnEditattrib16)
	ON_BN_CLICKED(IDC_EDITATTRIB16, OnEditattrib17)
	ON_BN_CLICKED(IDC_EDITATTRIB17, OnEditattrib18)
	ON_BN_CLICKED(IDC_EDITATTRIB18, OnEditattrib19)
	ON_BN_CLICKED(IDC_EDITATTRIB19, OnEditattrib20)
	ON_BN_CLICKED(IDC_EDITATTRIB20, OnEditattrib21)
	ON_BN_CLICKED(IDC_EDITATTRIB21, OnEditattrib22)
	ON_BN_CLICKED(IDC_EDITATTRIB22, OnEditattrib23)
	ON_BN_CLICKED(IDC_EDITATTRIB23, OnEditattrib24)
	ON_BN_CLICKED(IDC_EDITATTRIB24, OnEditattrib25)
	
	
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// od_tabattrib_art message handlers

void od_tabattrib_art::OnEditattrib1() 
{
	EditAttrib(0);
}

void od_tabattrib_art::OnEditattrib2() 
{
	EditAttrib(1);
}
void od_tabattrib_art::OnEditattrib3() 
{
	EditAttrib(2);
}
void od_tabattrib_art::OnEditattrib4() 
{
	EditAttrib(3);
}
void od_tabattrib_art::OnEditattrib5() 
{
	EditAttrib(4);
}
void od_tabattrib_art::OnEditattrib6() 
{
	EditAttrib(5);
}
void od_tabattrib_art::OnEditattrib7() 
{
	EditAttrib(6);
}
void od_tabattrib_art::OnEditattrib8() 
{
	EditAttrib(7);
}
void od_tabattrib_art::OnEditattrib9() 
{
	EditAttrib(8);
}
void od_tabattrib_art::OnEditattrib10() 
{
	EditAttrib(9);
}
void od_tabattrib_art::OnEditattrib11() 
{
	EditAttrib(10);
}
void od_tabattrib_art::OnEditattrib12() 
{
	EditAttrib(11);
}
void od_tabattrib_art::OnEditattrib13() 
{
	EditAttrib(12);
}
void od_tabattrib_art::OnEditattrib14() 
{
	EditAttrib(13);
}
void od_tabattrib_art::OnEditattrib15() 
{
	EditAttrib(14);
}
void od_tabattrib_art::OnEditattrib16() 
{
	EditAttrib(15);
}
void od_tabattrib_art::OnEditattrib17() 
{
	EditAttrib(16);
}
void od_tabattrib_art::OnEditattrib18() 
{
	EditAttrib(17);
}
void od_tabattrib_art::OnEditattrib19() 
{
	EditAttrib(18);
}
void od_tabattrib_art::OnEditattrib20() 
{
	EditAttrib(19);
}
void od_tabattrib_art::OnEditattrib21() 
{
	EditAttrib(20);
}
void od_tabattrib_art::OnEditattrib22() 
{
	EditAttrib(21);
}
void od_tabattrib_art::OnEditattrib23() 
{
	EditAttrib(22);
}
void od_tabattrib_art::OnEditattrib24() 
{
	EditAttrib(23);
}
void od_tabattrib_art::OnEditattrib25() 
{
	EditAttrib(24);
}


void od_tabattrib_art::OnPutatrib1() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[0].name);
		UpdateData(FALSE);
	}
}

void od_tabattrib_art::OnPutatrib2() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[1].name);
		UpdateData(FALSE);
	}
}

void od_tabattrib_art::OnPutatrib3() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[2].name);
		UpdateData(FALSE);
	}
}

void od_tabattrib_art::OnPutatrib4() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[3].name);
		UpdateData(FALSE);
	}
}

void od_tabattrib_art::OnPutatrib5() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[4].name);
		UpdateData(FALSE);
	}
}

void od_tabattrib_art::OnPutatrib6() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[5].name);
		UpdateData(FALSE);
	}
}

void od_tabattrib_art::OnPutatrib7() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[6].name);
		UpdateData(FALSE);
	}
}

void od_tabattrib_art::OnPutatrib8() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[7].name);
		UpdateData(FALSE);
	}
}
void od_tabattrib_art::OnPutatrib9() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[8].name);
		UpdateData(FALSE);
	}
}
void od_tabattrib_art::OnPutatrib10() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[9].name);
		UpdateData(FALSE);
	}
}
void od_tabattrib_art::OnPutatrib11() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[10].name);
		UpdateData(FALSE);
	}
}
void od_tabattrib_art::OnPutatrib12() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[11].name);
		UpdateData(FALSE);
	}
}
void od_tabattrib_art::OnPutatrib13() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[12].name);
		UpdateData(FALSE);
	}
}
void od_tabattrib_art::OnPutatrib14() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[13].name);
		UpdateData(FALSE);
	}
}
void od_tabattrib_art::OnPutatrib15() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[14].name);
		UpdateData(FALSE);
	}
}


void od_tabattrib_art::OnPutatrib16() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[15].name);
		UpdateData(FALSE);
	}
}
void od_tabattrib_art::OnPutatrib17() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[16].name);
		UpdateData(FALSE);
	}
}
void od_tabattrib_art::OnPutatrib18() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[17].name);
		UpdateData(FALSE);
	}
}
void od_tabattrib_art::OnPutatrib19() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[18].name);
		UpdateData(FALSE);
	}
}
void od_tabattrib_art::OnPutatrib20() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[19].name);
		UpdateData(FALSE);
	}
}
void od_tabattrib_art::OnPutatrib21() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[20].name);
		UpdateData(FALSE);
	}
}
void od_tabattrib_art::OnPutatrib22() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[21].name);
		UpdateData(FALSE);
	}
}
void od_tabattrib_art::OnPutatrib23() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[22].name);
		UpdateData(FALSE);
	}
}
void od_tabattrib_art::OnPutatrib24() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[23].name);
		UpdateData(FALSE);
	}
}
void od_tabattrib_art::OnPutatrib25() 
{
	int index = m_alist.GetCurSel();
	if (index >= 0) {
		m_alist.GetText(index,myattrib[24].name);
		UpdateData(FALSE);
	}
}




//------------------------------------------------------------
void od_tabattrib_art::OnDelattrib1() 
{
		myattrib[0].name  ="";
		UpdateData(FALSE);
}

void od_tabattrib_art::OnDelattrib2() 
{
		myattrib[1].name  ="";
		UpdateData(FALSE);
}

void od_tabattrib_art::OnDelattrib3() 
{
		myattrib[2].name  ="";
		UpdateData(FALSE);
}

void od_tabattrib_art::OnDelattrib4() 
{
		myattrib[3].name  ="";
		UpdateData(FALSE);
}
void od_tabattrib_art::OnDelattrib5() 
{
		myattrib[4].name  ="";
		UpdateData(FALSE);
}
void od_tabattrib_art::OnDelattrib6() 
{
		myattrib[5].name  ="";
		UpdateData(FALSE);
}
void od_tabattrib_art::OnDelattrib7() 
{
		myattrib[6].name  ="";
		UpdateData(FALSE);
}
void od_tabattrib_art::OnDelattrib8() 
{
		myattrib[7].name  ="";
		UpdateData(FALSE);
}
void od_tabattrib_art::OnDelattrib9() 
{
		myattrib[8].name  ="";
		UpdateData(FALSE);
}
void od_tabattrib_art::OnDelattrib10() 
{
		myattrib[9].name  ="";
		UpdateData(FALSE);
}
void od_tabattrib_art::OnDelattrib11() 
{
		myattrib[10].name  ="";
		UpdateData(FALSE);
}
void od_tabattrib_art::OnDelattrib12() 
{
		myattrib[11].name  ="";
		UpdateData(FALSE);
}
void od_tabattrib_art::OnDelattrib13() 
{
		myattrib[12].name  ="";
		UpdateData(FALSE);
}

void od_tabattrib_art::OnDelattrib14() 
{
		myattrib[13].name  ="";
		UpdateData(FALSE);
}

void od_tabattrib_art::OnDelattrib15() 
{
		myattrib[14].name  ="";
		UpdateData(FALSE);
}


void od_tabattrib_art::OnDelattrib16() 
{
		myattrib[15].name  ="";
		UpdateData(FALSE);
}

void od_tabattrib_art::OnDelattrib17() 
{
		myattrib[16].name  ="";
		UpdateData(FALSE);
}

void od_tabattrib_art::OnDelattrib18() 
{
		myattrib[17].name  ="";
		UpdateData(FALSE);
}

void od_tabattrib_art::OnDelattrib19() 
{
		myattrib[18].name  ="";
		UpdateData(FALSE);
}

void od_tabattrib_art::OnDelattrib20() 
{
		myattrib[19].name  ="";
		UpdateData(FALSE);
}

void od_tabattrib_art::OnDelattrib21() 
{
		myattrib[20].name  ="";
		UpdateData(FALSE);
}

void od_tabattrib_art::OnDelattrib22() 
{
		myattrib[21].name  ="";
		UpdateData(FALSE);
}

void od_tabattrib_art::OnDelattrib23() 
{
		myattrib[22].name  ="";
		UpdateData(FALSE);
}
void od_tabattrib_art::OnDelattrib24() 
{
		myattrib[23].name  ="";
		UpdateData(FALSE);
}
void od_tabattrib_art::OnDelattrib25() 
{
		myattrib[24].name  ="";
		UpdateData(FALSE);
}


BOOL od_tabattrib_art::OnInitDialog() 
{
	CDialog::OnInitDialog();
	SetWindowText(Caption);
	m_alist.ResetContent();

	POSITION p = mycol->GetHeadPosition();
	while (p) {
		CString x;
		x = mycol->GetAt(p);
		m_alist.AddString(x);
		mycol->GetNext(p);
	}
	edit.LoadBitmap(IDB_EDIT);
	zuord.LoadBitmap(IDB_ZUWEISEN);
	loesch.LoadBitmap(IDB_LOESCHEN);


	int i = 0;
	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB1))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB1))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB0))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT1)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT1)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB1)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB1)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB1)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB0)->ShowWindow(FALSE);
	}

	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB2))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB2))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB1))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT2)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT2)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB2)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB2)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB2)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB1)->ShowWindow(FALSE);
	}

	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB3))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB3))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB2))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT3)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT3)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB3)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB3)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB3)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB2)->ShowWindow(FALSE);
	}

	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB4))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB4))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB3))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT4)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT4)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB4)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB4)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB4)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB3)->ShowWindow(FALSE);
	}

	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB5))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB5))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB4))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT5)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT5)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB5)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB5)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB5)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB4)->ShowWindow(FALSE);
	}

	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB6))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB6))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB5))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT6)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT6)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB6)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB6)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB6)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB5)->ShowWindow(FALSE);
	}

	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB7))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB7))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB6))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT7)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT7)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB7)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB7)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB7)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB6)->ShowWindow(FALSE);
	}

	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB8))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB8))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB7))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT8)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT8)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB8)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB8)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB8)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB7)->ShowWindow(FALSE);
	}

	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB9))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB9))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB8))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT9)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT9)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB9)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB9)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB9)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB8)->ShowWindow(FALSE);
	}

	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB10))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB10))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB9))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT10)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT10)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB10)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB10)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB10)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB9)->ShowWindow(FALSE);
	}

	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB11))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB11))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB10))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT11)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT11)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB11)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB11)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB11)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB10)->ShowWindow(FALSE);
	}

	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB12))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB12))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB11))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT12)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT12)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB12)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB12)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB12)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB11)->ShowWindow(FALSE);
	}

	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB13))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB13))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB12))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT13)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT13)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB13)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB13)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB13)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB12)->ShowWindow(FALSE);
	}

	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB14))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB14))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB13))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT14)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT14)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB14)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB14)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB14)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB13)->ShowWindow(FALSE);
	}
	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB15))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB15))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB14))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT15)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT15)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB15)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB15)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB15)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB14)->ShowWindow(FALSE);
	}


	//Enterprise
	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB16))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB16))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB15))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT16)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT16)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB16)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB16)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB16)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB15)->ShowWindow(FALSE);
	}
	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB17))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB17))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB16))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT17)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT17)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB17)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB17)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB17)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB16)->ShowWindow(FALSE);
	}
	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB18))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB18))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB17))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT18)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT18)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB18)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB18)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB18)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB17)->ShowWindow(FALSE);
	}
	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB19))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB19))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB18))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT19)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT19)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB19)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB19)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB19)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB18)->ShowWindow(FALSE);
	}
	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB20))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB20))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB19))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT20)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT20)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB20)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB20)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB20)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB19)->ShowWindow(FALSE);
	}
	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB21))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB21))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB20))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT21)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT21)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB21)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB21)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB21)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB20)->ShowWindow(FALSE);
	}
	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB22))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB22))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB21))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT22)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT22)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB22)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB22)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB22)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB21)->ShowWindow(FALSE);
	}
	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB23))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB23))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB22))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT23)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT23)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB23)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB23)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB23)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB22)->ShowWindow(FALSE);
	}
	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB24))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB24))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB23))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT24)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT24)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB24)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB24)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB24)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB23)->ShowWindow(FALSE);
	}
	if (i <= maxattrib) {
		((CButton*) GetDlgItem(IDC_PUTATRIB25))->SetBitmap(HBITMAP(zuord));
		((CButton*) GetDlgItem(IDC_DELATTRIB25))->SetBitmap(HBITMAP(loesch));
		((CButton*) GetDlgItem(IDC_EDITATTRIB24))->SetBitmap(HBITMAP(edit));
		GetDlgItem(IDC_ATTRIBTEXT25)->SetWindowText(myattrib[i].description);
		++i;
	} else {
		GetDlgItem(IDC_ATTRIBTEXT25)->ShowWindow(FALSE);
		GetDlgItem(IDC_PUTATRIB25)->ShowWindow(FALSE);
		GetDlgItem(IDC_ATTRIB25)->ShowWindow(FALSE);
		GetDlgItem(IDC_DELATTRIB25)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDITATTRIB24)->ShowWindow(FALSE);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void od_tabattrib_art::OnOK() 
{
	CDialog::OnOK();
}

void od_tabattrib_art::putit(CString s)
{
}

#include "DynDialogEx.h"
void od_tabattrib_art::EditAttrib(int iNr)
{
	ASSERT(iNr >= 0);
	CDynDialogEx dlg(this);
	dlg.SetWindowTitle(_T("Text editieren"));
	CString strEditBuf = myattrib[iNr].name;
	dlg.InitInputBox((void*)&strEditBuf, false /*mehrzeilig*/);
	if (dlg.DoModal() == IDOK) {
		myattrib[iNr].name = strEditBuf;
		UpdateData(FALSE);
	}
}


