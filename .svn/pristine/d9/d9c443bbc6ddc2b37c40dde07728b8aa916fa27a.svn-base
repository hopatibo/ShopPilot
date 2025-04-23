// NeuesLayoutDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "shop.h"
#include "IstoolDoc.h"
#include "NeuesLayoutDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld NeuesLayoutDlg 


NeuesLayoutDlg::NeuesLayoutDlg(CIstoolDoc *d , CWnd* pParent /*=NULL*/)
	: CDialog(NeuesLayoutDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(NeuesLayoutDlg)
	m_text = _T("");
	m_namenaendern = FALSE;
	m_textaendern = -1;
	//}}AFX_DATA_INIT
	selected_layout = -1;
	pd = d;
	myshop = &(pd->m_shop);

	bitBoth.LoadBitmap(IDB_LAYOUT_BOTH);
	bitLeft.LoadBitmap(IDB_LAYOUT_LEFT);
	bitRight.LoadBitmap(IDB_LAYOUT_RIGHT);
	bitNone.LoadBitmap(IDB_LAYOUT_NONE);
}


void NeuesLayoutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(NeuesLayoutDlg)
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(NeuesLayoutDlg, CDialog)
	//{{AFX_MSG_MAP(NeuesLayoutDlg)
	ON_BN_CLICKED(IDC_SPEICHERNUNTER, OnSpeichernunter)
	ON_BN_CLICKED(IDC_RADIO1, OnBnClickedRadio1)
	ON_BN_CLICKED(IDC_RADIO2, OnBnClickedRadio2)
	ON_BN_CLICKED(IDC_RADIO3, OnBnClickedRadio3)
	ON_BN_CLICKED(IDC_RADIO4, OnBnClickedRadio4)
	ON_BN_CLICKED(IDC_BTN_HINWEISE, OnBnClickedBtnHinweise)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten NeuesLayoutDlg 

BOOL NeuesLayoutDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	switch(myshop->ShopLayout) {
	case CShop::Layouts::LO_BOTH: 
		GetDlgItem(IDC_RADIO1)->EnableWindow(0); 
		OnBnClickedRadio1();
		break;
	case CShop::Layouts::LO_LEFT: 
		GetDlgItem(IDC_RADIO2)->EnableWindow(0); 
		OnBnClickedRadio2();
		break;
	case CShop::Layouts::LO_RIGHT: 
		GetDlgItem(IDC_RADIO3)->EnableWindow(0); 
		OnBnClickedRadio3();
		break;
	case CShop::Layouts::LO_NONE: 
		GetDlgItem(IDC_RADIO4)->EnableWindow(0); 
		OnBnClickedRadio4();
		break;
	}
	selected_layout = -1;
	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

#include "styletempl.h"
void NeuesLayoutDlg::OnSpeichernunter() 
{

	CShop::Layouts temp_l;
	CFrame *temp_f;
	POSITION temp_p; 
	BOOL temp_ien;

	if (selected_layout == -1) { 
		AfxMessageBox((CString)"Sie haben keine Bildschirmaufteilung gewählt.\n" +
		              (CString)"Bitte wählen Sie den gewünschten Typ aus.");
		return;
	}
	temp_l = myshop->ShopLayout; //merken
	temp_ien = myshop->index2.enabled; //merken

	// für basiclayout wird index2 nicht benötigt
	if  ((myshop->ShopLayout == CShop::LO_BOTH) &&  // von Basic nach anders Layout
		((CShop::Layouts) selected_layout != CShop::LO_BOTH)) {
			myshop->index2.enabled = TRUE;
			myshop->lv_index_datei = TRUE;
	} else {
		if  ((myshop->ShopLayout != CShop::LO_BOTH) &&  // von anderem Layout nach Basic
		((CShop::Layouts) selected_layout == CShop::LO_BOTH)) 
			myshop->index2.enabled = FALSE;
			myshop->lv_index_datei = FALSE;
	}
	
	// falls Navigation  vorhanden
	// entfernen
	if (((myshop->ShopLayout == CShop::LO_LEFT) || 
	   (myshop->ShopLayout == CShop::LO_NONE)) &&
	   (((CShop::Layouts) selected_layout == CShop::LO_BOTH) ||
	   ((CShop::Layouts) selected_layout == CShop::LO_RIGHT)))
	{
		POSITION p = pd->myframes.GetHeadPosition();
		CFrame *f;
		while (p) { 
			f = pd->myframes.GetAt(p);
			if (f->GetType() == CFrame::FT_NAVI) {
				temp_f =f;
				temp_p =p;
				pd->myframes.RemoveAt(p);
				break;
			}
			pd->myframes.GetNext(p);
		}
		myshop->ShopLayout = (CShop::Layouts) selected_layout;
		if (!pd->myfilesaveas()) {
		// alten Zustand wieder herstellen;
			myshop->ShopLayout = temp_l;
			myshop->index2.enabled = temp_ien;
			pd->myframes.AddTail(temp_f);
		}
	} else {
		if (((myshop->ShopLayout == CShop::LO_BOTH) || 
	   (myshop->ShopLayout == CShop::LO_RIGHT)) &&
	   (((CShop::Layouts) selected_layout == CShop::LO_NONE) ||
	   ((CShop::Layouts) selected_layout == CShop::LO_LEFT)))
		{
			// NAVIFRAME hinzufügen
			CFrame*	f = new CFrame();
			f->SetType(CFrame::FT_NAVI);
			f->SetTemplate(CStyleTempl::Find(myshop->m_SelStyleName)->NaviTempl);

			POSITION p = pd->myframes.AddTail(f);
			myshop->ShopLayout = (CShop::Layouts) selected_layout;
			if (!pd->myfilesaveas()) {
			// alten Zustand wieder herstellen;
				pd->myframes.RemoveAt(p);
				myshop->index2.enabled = temp_ien;
				myshop->ShopLayout = temp_l;
				delete f;
			}
		
		} else	{
			myshop->ShopLayout = (CShop::Layouts) selected_layout;
			if (!pd->myfilesaveas()) {
				myshop->ShopLayout = temp_l;
			}
		}
	}
	EndDialog(IDOK);
}

void NeuesLayoutDlg::DoSave()
{
	if (!pd->myfilesaveas()) {
		
	}
}

void NeuesLayoutDlg::OnBnClickedRadio1()
{
	CStatic* ps = (CStatic*)this->GetDlgItem(IDC_BM1);
	ps->SetBitmap((HBITMAP)bitBoth);
	selected_layout = CShop::Layouts::LO_BOTH;
}

void NeuesLayoutDlg::OnBnClickedRadio2()
{
	CStatic* ps = (CStatic*)this->GetDlgItem(IDC_BM1);
	ps->SetBitmap((HBITMAP)bitLeft);
	selected_layout = CShop::Layouts::LO_LEFT;
}

void NeuesLayoutDlg::OnBnClickedRadio3()
{
	CStatic* ps = (CStatic*)this->GetDlgItem(IDC_BM1);
	ps->SetBitmap((HBITMAP)bitRight);
	selected_layout = CShop::Layouts::LO_RIGHT;
}

void NeuesLayoutDlg::OnBnClickedRadio4()
{
	CStatic* ps = (CStatic*)this->GetDlgItem(IDC_BM1);
	ps->SetBitmap((HBITMAP)bitNone);
	selected_layout = CShop::Layouts::LO_NONE;
}

void NeuesLayoutDlg::OnBnClickedBtnHinweise()
{
	AfxMessageBox("Tip: Verwenden Sie einen der Demoshops als \
Grundlage für Ihren Shop.\r\nMöchten Sie dennoch einen Shop von Grund auf neu \
erstellen,\r\nso verzichten Sie auf Frames. Alle in den Framelayouts verwendeten\r\n\
Features (Navigation, sichtbarer Warenkorb) können auch leicht im\r\n\
framelosen Layout realisiert werden.");
}
