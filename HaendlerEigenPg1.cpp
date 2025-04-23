// HaendlerEigenPg1.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "IstoolDoc.h"
#include "Util.h"
#include "HaendlerErw.h"
#include "haendlerprop.h"
#include "subcatsetdlg.h"
#include "haendlereigenpg1.h"

// Wo wurden die benutzt? Kompiliert auch ohne includes fehlerfrei
//#include "pilotini.h"
//#include <stdio.h>
//#include <process.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// PropertyPage CHaendlerEigenPg1 


CHaendlerEigenPg1::CHaendlerEigenPg1() : 
	CPropertyPageExt(CHaendlerEigenPg1::IDD)
{
	//{{AFX_DATA_INIT(CHaendlerEigenPg1)
	m_email_order = _T("");
	m_email_reply = _T("");
	m_vorlage_haendler = _T("");
	m_vorlage_kunde = _T("");
	m_zusatz = _T("");
	m_name = _T("");
	m_logo = _T("");
	m_url = _T("");
	m_ident = 0;
	m_msubj = _T("");
	m_csubj = _T("");
	//}}AFX_DATA_INIT

}



void CHaendlerEigenPg1::DoDataExchange(CDataExchange* pDX)
{
	//DDX_EMAIL_ORDER(pDX, IDC_EMAIL_ORDER, m_email_order);
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHaendlerEigenPg1)
	DDX_Control(pDX, IDC_SUBCAT, m_subcat);
	DDX_Text(pDX, IDC_EMAIL_ORDER, m_email_order);
	DDX_Text(pDX, IDC_EMAIL_REPLY, m_email_reply);
	DDX_Text(pDX, IDC_VORLAGE_HAENDLER, m_vorlage_haendler);
	DDX_Text(pDX, IDC_VORLAGEKUNDE, m_vorlage_kunde);
	DDX_Text(pDX, IDC_ZUSATZ, m_zusatz);
	DDX_Text(pDX, ID_NAME, m_name);
	DDX_Text(pDX, IDC_LOGO, m_logo);
	DDX_Text(pDX, IDC_URL, m_url);
	DDX_Text(pDX, IDC_IDENT, m_ident);
	DDX_Text(pDX, IDC_MSUBJ, m_msubj);
	DDX_Text(pDX, IDC_CSUBJ, m_csubj);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CHaendlerEigenPg1, CDialog)
	//{{AFX_MSG_MAP(CHaendlerEigenPg1)
	ON_BN_CLICKED(IDC_EDITVORLAGE, OnEditvorlage1)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw1)
	ON_BN_CLICKED(IDC_EDITVORLAGE2, OnEditvorlage2)
	ON_BN_CLICKED(IDC_VORL_AUSW2, OnVorlAusw2)
	ON_BN_CLICKED(IDC_EDITVORLAGE3, OnEditvorlage3)
	ON_BN_CLICKED(IDC_VORL_AUSW3, OnVorlAusw3)
	ON_BN_CLICKED(IDC_ERWEITERT, OnErweitert)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BUTTON1, OnBnClickedButton1)
	ON_CBN_SELCHANGE(IDC_SUBCAT, OnCbnSelchangeSubcat)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CHaendlerEigenPg1 
void CHaendlerEigenPg1::OnEditvorlage1() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_vorlage_kunde);
}

void CHaendlerEigenPg1::OnVorlAusw1() 
{
	UpdateData();
	char *filter ="Mail-Vorlage (*.txt)|*.txt|HTML-Mail Vorlage (*.html,*.htm)|*.htm;*.html|Alle Dateien (*.*)|*.*||";

	CFileDialog fd(TRUE,NULL,m_VorlagenVerz + "\\*.txt",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	if (fd.DoModal() == IDOK)
		m_vorlage_kunde=CUtil::xGetFile(fd.GetPathName(),m_VorlagenVerz);
	UpdateData(FALSE);
}

void CHaendlerEigenPg1::OnEditvorlage2() 
{
  	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_vorlage_haendler);
}

void CHaendlerEigenPg1::OnVorlAusw2() 
{
	UpdateData();
	char *filter ="Mail-Vorlage (*.txt)|*.txt|HTML-Mail Vorlage (*.html,*.htm)|*.htm;*.html|Alle Dateien (*.*)|*.*||";

	CFileDialog fd(TRUE,NULL,m_VorlagenVerz + "\\*.txt",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	if (fd.DoModal() == IDOK)
		m_vorlage_haendler=CUtil::xGetFile(fd.GetPathName(),m_VorlagenVerz);
	UpdateData(FALSE);
}

void CHaendlerEigenPg1::OnEditvorlage3() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_logo);
}

void CHaendlerEigenPg1::OnVorlAusw3() 
{
	UpdateData();
	char *filter ="compuserve Bitmap (*.gif)|*.gif|JEPG Bilddatei (*.jpg;*.jepg)|*.jpg; *.jepg|Alle Dateien (*.*)|*.*||";

	CFileDialog fd(TRUE,NULL,m_VorlagenVerz+"\\*.gif",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);
	if (fd.DoModal() == IDOK)
		m_logo=CUtil::xGetFile(fd.GetPathName(),m_VorlagenVerz);

	UpdateData(FALSE);
}

void CHaendlerEigenPg1::Updatelistbox()
{
	m_subcat.EnableWindow();
	m_subcat.ResetContent();
	if (m_subcatids.GetCount() <= 1) {
		POSITION p = m_pSheet->m_pDoc->mysubcatalogs.GetHeadPosition();
		int indexsel = m_subcat.InsertString(0,"<Hauptkatalog>");
		m_subcat.SetItemDataPtr(indexsel,(void*) -1);
		if (m_subcatids.IsEmpty()) m_subcatids.Add(-1);
		int i = 1;
		while (p) { 
			CSubCatalog *scat = m_pSheet->m_pDoc->mysubcatalogs.GetAt(p);
			CString nr;
			nr.Format("%2d - %s (%s)",scat->subcatid,scat->name,scat->langname);
			int index = m_subcat.InsertString(i,nr);
			if (scat->subcatid == m_subcatids[0]) indexsel = index; 
			m_subcat.SetItemDataPtr(index,(void*) scat->subcatid);
			m_pSheet->m_pDoc->mysubcatalogs.GetNext(p);
			++i;
		}
		m_subcat.SetCurSel(indexsel);
	} else {
		int indexsel = m_subcat.InsertString(0,"<Mehrfachauswahl>");
		m_subcat.SetItemDataPtr(indexsel,(void*) -2);
		m_subcat.SetCurSel(0);
		m_subcat.EnableWindow(FALSE);
	}

	UpdateData(FALSE);	
}


BOOL CHaendlerEigenPg1::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	Updatelistbox();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void CHaendlerEigenPg1::OnOK() 
{
	CPropertyPage::OnOK();
}

void CHaendlerEigenPg1::OnErweitert() 
{
	CHaendlerErw dlg;

	dlg.m_VorlagenVerz = m_VorlagenVerz;

	dlg.m_vorlage2_haendler = m_vorlage2_haendler;
	dlg.m_email2_order = m_email2_order;
	dlg.m_email_formular = m_email_formular;

	if (IDOK == dlg.DoModal()) {
		if ((m_vorlage2_haendler != dlg.m_vorlage2_haendler) || 
			(m_email2_order != dlg.m_email2_order) || 
			(m_email_formular != dlg.m_email_formular)) {
			m_vorlage2_haendler = dlg.m_vorlage2_haendler;
			m_email2_order = dlg.m_email2_order;
			m_email_formular = dlg.m_email_formular;
			SetModified();
		}
		
		
	}
}

BOOL CHaendlerEigenPg1::CheckValues()
{
	UpdateData();

	if ((m_ident < 1000000) || (m_ident > 9999999)) {
		AfxMessageBox("Der Wert der Händler Identifikation muss\nzwischen 1.000.000 und 9.999.999 liegen!", MB_ICONSTOP);
		return false;
	}

	if (m_email_order.IsEmpty()) {
		AfxMessageBox("Das Feld \"E-Mail f. Bestellungen\" muss angegeben werden.",MB_ICONSTOP);
		return false;
	}
	if (m_email_reply.IsEmpty()) {
		AfxMessageBox("Das Feld \"E-Mail Absender Antwort\" muss angegeben werden.",MB_ICONSTOP);
		return false;
	}


	if (m_ident != atoi(m_pSheet->m_pHaendler->Gethid())) { // HID auf Eindeutigkeit prüfen
		POSITION pos = m_pSheet->m_pDoc->myhaendlerlist.GetHeadPosition();
		while (pos) {
			CHaendlerData *pData = m_pSheet->m_pDoc->myhaendlerlist.GetAt(pos);
			int hid = atoi(pData->Gethid());
			if (hid == m_ident) {
				AfxMessageBox("Die Händler Identifikation ist bereits vergeben!", MB_ICONSTOP);
				return false;
			}
			m_pSheet->m_pDoc->myhaendlerlist.GetNext(pos);
		}
	}

	return true;
}
// mehr Subkatalog 
void CHaendlerEigenPg1::OnBnClickedButton1()
{
	CSubCatSetDlg dlg(&m_subcatids,&(m_pSheet->m_pDoc->mysubcatalogs));
	if (IDOK == dlg.DoModal()) {
		Updatelistbox();
	}
}

void CHaendlerEigenPg1::OnCbnSelchangeSubcat()
{
	int index = m_subcat.GetCurSel();
	int id = (int) m_subcat.GetItemDataPtr(index);
	if (id != -2) {
		// Einfachauswahl
		m_subcatids.RemoveAll();
		m_subcatids.Add(id);
	} else {
		// Mehrfachauswahl
		/* So lassen wie es ist */
	}
}

void CHaendlerEigenPg1::ResizeCtrls(int width,int height) {
	CWnd *pwnd = NULL;
	CRect r;
	GetDlgItem(ID_NAME)->GetWindowRect(&r);
	ScreenToClient(&r);

	int nEditHeight = r.Height();
	int nOffsetX = r.left;
	int nMaxWidth = width - nOffsetX;// - nOffsetX - nBorderRight;

	r = CRect(nOffsetX, r.top, nOffsetX + nMaxWidth, r.top + nEditHeight);
	GetDlgItem(ID_NAME)->MoveWindow(&r);

	/****** Edit-Boxen positionieren *****/
	CArray<int, int> edits;
	edits.Add(IDC_IDENT);
	edits.Add(IDC_SUBCAT);
	edits.Add(IDC_ZUSATZ);
	edits.Add(IDC_URL);
	edits.Add(IDC_LOGO);
	edits.Add(IDC_EMAIL_ORDER);
	edits.Add(IDC_MSUBJ);
	edits.Add(IDC_VORLAGE_HAENDLER);
	edits.Add(IDC_EMAIL_REPLY);
	edits.Add(IDC_CSUBJ);
	edits.Add(IDC_VORLAGEKUNDE);

	for (int i = 0; i < edits.GetCount(); i++) {
		pwnd = GetDlgItem(edits[i]);
		pwnd->GetWindowRect(&r);
		ScreenToClient(&r);
		r = CRect(nOffsetX, r.top, nOffsetX + nMaxWidth, r.bottom);
		pwnd->MoveWindow(&r);
	}

	/****** Btns positionieren *****/
	CArray<int, int> btn_r;
	CArray<int, int> btn_l;
	btn_r.Add(IDC_EDITVORLAGE3);
	btn_r.Add(IDC_EDITVORLAGE2);
	btn_r.Add(IDC_EDITVORLAGE);
	btn_l.Add(IDC_VORL_AUSW3);
	btn_l.Add(IDC_VORL_AUSW2);
	btn_l.Add(IDC_VORL_AUSW);
	
	for (int i = 0; i < btn_r.GetCount(); i++) {
		CRect r_r;
		CRect r_l;

		pwnd = GetDlgItem(btn_r[i]);
		pwnd->GetWindowRect(&r_r);
		ScreenToClient(&r_r); 
		r_r = CRect(nOffsetX + nMaxWidth - r_r.Width(), r_r.top, nOffsetX + nMaxWidth, r_r.bottom);
		pwnd->MoveWindow(&r_r);
		
		pwnd = GetDlgItem(btn_l[i]);
		pwnd->GetWindowRect(&r_l);
		ScreenToClient(&r_l); 
		r_l = CRect(r_r.left - 5 - r_l.Width(), r_l.top, r_r.left - 5, r_l.bottom);
		pwnd->MoveWindow(&r_l);
	}

	pwnd = GetDlgItem(IDC_BUTTON1);
	pwnd->GetWindowRect(&r);
	ScreenToClient(&r); 
	r = CRect(nOffsetX + nMaxWidth - r.Width(), r.top, nOffsetX + nMaxWidth, r.bottom);
	pwnd->MoveWindow(&r);
}

void CHaendlerEigenPg1::EnableDialog(BOOL show) {
	CArray<int, int> ctrls;
	ctrls.Add(ID_NAME);
	ctrls.Add(IDC_SUBCAT);
	ctrls.Add(IDC_IDENT);
	ctrls.Add(IDC_ZUSATZ);
	ctrls.Add(IDC_URL);
	ctrls.Add(IDC_LOGO);
	ctrls.Add(IDC_EMAIL_ORDER);
	ctrls.Add(IDC_MSUBJ);
	ctrls.Add(IDC_VORLAGE_HAENDLER);
	ctrls.Add(IDC_EMAIL_REPLY);
	ctrls.Add(IDC_CSUBJ);
	ctrls.Add(IDC_VORLAGEKUNDE);

	ctrls.Add(IDC_EDITVORLAGE3);
	ctrls.Add(IDC_EDITVORLAGE2);
	ctrls.Add(IDC_EDITVORLAGE);
	ctrls.Add(IDC_VORL_AUSW3);
	ctrls.Add(IDC_VORL_AUSW2);
	ctrls.Add(IDC_VORL_AUSW);

	ctrls.Add(IDC_BUTTON1);
	ctrls.Add(IDC_ERWEITERT);

	for (int i = 0; i < ctrls.GetCount(); i++) {
		GetDlgItem(ctrls[i])->EnableWindow(show);
	}
}
BOOL CHaendlerEigenPg1::OnSetActive()
{
	EnableDialog((BOOL)m_pSheet->m_pHaendler);
	return CPropertyPageExt::OnSetActive();
}
