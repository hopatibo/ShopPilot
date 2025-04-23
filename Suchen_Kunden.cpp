// Suchen_Kunden.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "Suchen_Kunden.h"
#include "mylists.h"
#include ".\suchen_kunden.h"
#include "shop.h"
#include "catattrib.h"
#include "FilterObj.h"
// CSuchen_Kunden-Dialogfeld

IMPLEMENT_DYNAMIC(CSuchen_Kunden, CDialog)
CSuchen_Kunden::CSuchen_Kunden(CUserDataList* pIn, CUserDataList* pOut, CKundenFilterList *pKundenFilterList, CWnd* pParent /*=NULL*/)
	: CDialog(CSuchen_Kunden::IDD, pParent)
	, m_chkFirma(BST_UNCHECKED)
	, m_chkAnrede(BST_UNCHECKED)
	, m_chkVorname(BST_UNCHECKED)
	, m_chkName(BST_UNCHECKED)
	, m_chkPLZ(BST_UNCHECKED)
	, m_chkOrt(BST_UNCHECKED)
	, m_chkStrasse(BST_UNCHECKED)
	, m_chkLand(BST_UNCHECKED)
	, m_chkTelefon(BST_UNCHECKED)
	, m_chkFax(BST_UNCHECKED)
	, m_chkEmail(BST_UNCHECKED)
	, m_chkAnmerkung(BST_UNCHECKED)
	, m_chkKundennummer(BST_UNCHECKED)
	, m_chkTyp(BST_UNCHECKED)
	, m_chkLogin(BST_UNCHECKED)
	//, m_chkPasswort(BST_UNCHECKED)
	//, m_chkRabatt(BST_UNCHECKED)
	//, m_chkPreisfaktor(BST_UNCHECKED)
	, m_chkSubkatalog(BST_UNCHECKED)
	, m_chkHaendler(BST_UNCHECKED)
	, m_chkTeilwort(BST_CHECKED)
	, m_chkStartWith(BST_UNCHECKED)
	, m_chkCaseSensitive(BST_UNCHECKED)
	, m_strSuchbegriff("")
	, m_strSuchfilterName(_T(""))
{
	m_pIn = pIn;
	m_pOut = pOut;
	m_pOut->RemoveAll();
	m_pKundenFilterList = pKundenFilterList;
}

CSuchen_Kunden::~CSuchen_Kunden()
{
}

void CSuchen_Kunden::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Check(pDX, IDC_CHK_FIRMA, m_chkFirma);
	DDX_Check(pDX, IDC_CHK_ANREDE, m_chkAnrede);
	DDX_Check(pDX, IDC_CHK_VORNAME, m_chkVorname);
	DDX_Check(pDX, IDC_CHK_NAME, m_chkName);
	DDX_Check(pDX, IDC_CHK_PLZ, m_chkPLZ);
	DDX_Check(pDX, IDC_CHK_ORT, m_chkOrt);
	DDX_Check(pDX, IDC_CHK_STRASSE, m_chkStrasse);
	DDX_Check(pDX, IDC_CHK_LAND, m_chkLand);
	DDX_Check(pDX, IDC_CHK_TEL, m_chkTelefon);
	DDX_Check(pDX, IDC_CHK_FAX, m_chkFax);
	DDX_Check(pDX, IDC_CHK_EMAIL, m_chkEmail);
	DDX_Check(pDX, IDC_CHK_ANMERKUNG, m_chkAnmerkung);
	DDX_Check(pDX, IDC_CHK_USERID, m_chkKundennummer);
	DDX_Check(pDX, IDC_CHK_TYP, m_chkTyp);
	DDX_Check(pDX, IDC_CHK_LOGIN, m_chkLogin);
	//DDX_Check(pDX, IDC_CHK_PASSWORT, m_chkPasswort);
	//DDX_Check(pDX, IDC_CHK_RABATT, m_chkRabatt);
	//DDX_Check(pDX, IDC_CHK_PREISFAKTOR, m_chkPreisfaktor);
	DDX_Check(pDX, IDC_CHK_SUBKATALOG, m_chkSubkatalog);
	DDX_Check(pDX, IDC_CHK_HAENDLER, m_chkHaendler);
	DDX_Check(pDX, IDC_CHK_TEILWORT, m_chkTeilwort);
	DDX_Check(pDX, IDC_CHK_STARTWITH, m_chkStartWith);
	DDX_Check(pDX, IDC_CHK_CASESENSITIVE, m_chkCaseSensitive);
	DDX_Text(pDX, IDC_SUCHBEGRIFF, m_strSuchbegriff);
	DDX_Control(pDX, IDC_USERDEFFIELD, m_ctrlBenutzerdef);
	DDX_Text(pDX, IDC_SUCHFILTER, m_strSuchfilterName);
}


BEGIN_MESSAGE_MAP(CSuchen_Kunden, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_CHK_TEILWORT, OnBnClickedChkTeilwort)
	ON_BN_CLICKED(IDC_BTN_SAVEASFILTER, OnBnClickedBtnSaveasfilter)
	ON_EN_CHANGE(IDC_SUCHBEGRIFF, OnEnChangeSuchbegriff)
END_MESSAGE_MAP()

void CSuchen_Kunden::getSearchParams(CString &strSuchbegriff, BOOL &bTeilwort, BOOL &bMustStartWith, BOOL &bCaseSensitive, CStringList &searchDBNames, CStringList &searchNames) {
	UpdateData();

	strSuchbegriff = m_strSuchbegriff;
	searchDBNames.RemoveAll();
	searchNames.RemoveAll();

	bTeilwort = FALSE;
	bMustStartWith = FALSE;
	bCaseSensitive = FALSE;

	if (m_chkTeilwort == BST_CHECKED) {
		bTeilwort = TRUE;
		if (m_chkStartWith == BST_CHECKED) 
			bMustStartWith = TRUE;
	}

	if (m_chkCaseSensitive == BST_CHECKED) bCaseSensitive = TRUE;
	
	if (m_chkFirma == BST_CHECKED)		{ searchDBNames.AddTail(CN_FIRMA); searchNames.AddTail(DN_FIRMA); }
	if (m_chkAnrede == BST_CHECKED)		{ searchDBNames.AddTail(CN_ANREDE); searchNames.AddTail(DN_ANREDE); }
	if (m_chkVorname == BST_CHECKED)	{ searchDBNames.AddTail(CN_VORNAME); searchNames.AddTail(DN_VORNAME); }
	if (m_chkName == BST_CHECKED)		{ searchDBNames.AddTail(CN_NAME); searchNames.AddTail(DN_NAME); }
	if (m_chkPLZ == BST_CHECKED)		{ searchDBNames.AddTail(CN_PLZ); searchNames.AddTail(DN_PLZ); }
	if (m_chkOrt == BST_CHECKED)		{ searchDBNames.AddTail(CN_ORT); searchNames.AddTail(DN_ORT); }
	if (m_chkStrasse == BST_CHECKED)	{ searchDBNames.AddTail(CN_STRASSE); searchNames.AddTail(DN_STRASSE); }
	if (m_chkLand == BST_CHECKED)		{ searchDBNames.AddTail(CN_LKZ); searchNames.AddTail(DN_LKZ); }
	if (m_chkTelefon == BST_CHECKED)	{ searchDBNames.AddTail(CN_TEL); searchNames.AddTail(DN_TEL); }
	if (m_chkFax == BST_CHECKED)		{ searchDBNames.AddTail(CN_FAX); searchNames.AddTail(DN_FAX); }
	if (m_chkEmail == BST_CHECKED)		{ searchDBNames.AddTail(CN_EMAIL); searchNames.AddTail(DN_EMAIL); }
	if (m_chkAnmerkung == BST_CHECKED)	{ searchDBNames.AddTail(CN_ANMERKUNG); searchNames.AddTail(DN_ANMERKUNG); }
	if (m_chkKundennummer == BST_CHECKED) { searchDBNames.AddTail(CN_KUNDENID); searchNames.AddTail(DN_KUNDENID); }
	if (m_chkTyp == BST_CHECKED)		{ searchDBNames.AddTail(CN_CTYPE); searchNames.AddTail(DN_CTYPE); }
	if (m_chkLogin == BST_CHECKED)		{ searchDBNames.AddTail(CN_LOGIN); searchNames.AddTail(DN_LOGIN); }
	//if (m_chkPasswort == BST_CHECKED)	{ searchDBNames.AddTail(CN_PASSWD); searchNames.AddTail(DN_PASSWD); }
	//if (m_chkRabatt == BST_CHECKED)		{ searchDBNames.AddTail(CN_GENERALRABATT); searchNames.AddTail(DN_GENERALRABATT); }
	//if (m_chkPreisfaktor == BST_CHECKED) { searchDBNames.AddTail(CN_PREISFAKTOR); searchNames.AddTail(DN_PREISFAKTOR); }
	if (m_chkHaendler == BST_CHECKED)	{ searchDBNames.AddTail(CN_HAENDLER); searchNames.AddTail(DN_HAENDLER); }
	if (m_chkSubkatalog == BST_CHECKED) { searchDBNames.AddTail(CN_SUBCATID); searchNames.AddTail(DN_SUBCATID); }

	// Benutzerdef. Felder...
	// Benutzerdef. Felder
	int nSelBenutzerdef = m_ctrlBenutzerdef.GetCurSel();
	if (nSelBenutzerdef > 0) {
		CString strBenutzerdef = "";
		m_ctrlBenutzerdef.GetLBText(nSelBenutzerdef, strBenutzerdef);
		searchDBNames.AddTail(strBenutzerdef);
		searchNames.AddTail(strBenutzerdef);
	}
}

void CSuchen_Kunden::DoSearch() {
	CWaitCursor w;
	
	CString strSuchbegriff = "";
	BOOL bTeilwort = FALSE;
	BOOL bMustStartWith = FALSE;
	BOOL bCaseSensitive = FALSE;
	CStringList searchFields;
	CStringList searchNames;
	getSearchParams(strSuchbegriff, bTeilwort, bMustStartWith, bCaseSensitive, searchFields, searchNames);

	// Sinnvolle Suchparameter?
	if ((strSuchbegriff == "") || searchFields.IsEmpty()) return;

	POSITION pos = m_pIn->GetHeadPosition();
	while (pos) {
		CUserData *pUser = m_pIn->GetAt(pos);
		if (pUser->MatchDatabyDBName(strSuchbegriff, &searchFields, bCaseSensitive, bTeilwort, bMustStartWith)) {
			m_pOut->AddTail(pUser);
		}
		m_pIn->GetNext(pos);
	}

}

// CSuchen_Kunden-Meldungshandler

void CSuchen_Kunden::OnBnClickedOk()
{
	DoSearch();
	OnOK();
}

BOOL CSuchen_Kunden::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_ctrlBenutzerdef.AddString("");

	POSITION pos = CUserData::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName *pAtt = CUserData::extra_attrib_name.GetAt(pos);
		if (pAtt->datatype < CCatAttribName::BDD_MAX)
			m_ctrlBenutzerdef.AddString(pAtt->name);
		CUserData::extra_attrib_name.GetNext(pos);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CSuchen_Kunden::OnBnClickedChkTeilwort()
{
	UpdateData();
	if (m_chkTeilwort == BST_UNCHECKED) m_chkStartWith = BST_UNCHECKED;
	GetDlgItem(IDC_CHK_STARTWITH)->EnableWindow((m_chkTeilwort == BST_CHECKED));
	UpdateData(FALSE);
}

void CSuchen_Kunden::OnBnClickedBtnSaveasfilter()
{
	UpdateData();
	CString strSuchbegriff = "";
	BOOL bTeilwort = FALSE;
	BOOL bMustStartWith = FALSE;
	BOOL bCaseSensitive = FALSE;
	CStringList searchFields;
	CStringList searchNames;
	getSearchParams(strSuchbegriff, bTeilwort, bMustStartWith, bCaseSensitive, searchFields, searchNames);

	if (!strSuchbegriff) {
		AfxMessageBox("Bitte geben Sie einen Suchbegriff ein.");
		return;
	}

	if (searchNames.IsEmpty()) {
		AfxMessageBox("Bitte wählen Sie mindestens ein Feld aus das durchsucht werden soll.");
		return;
	}

	if (searchNames.GetCount() > 3) {
		AfxMessageBox("Filter können in maximal 3 Feldern gleichzeitig suchen.\nBitte reduzieren Sie die Anzahl der zu durchsuchenden Felder");
		return;
	}

	CKundenFilter *f = new CKundenFilter();
	f->operation = CKundenFilter::opmode::or;
	f->name = m_strSuchfilterName;
	
	POSITION pos = searchNames.GetHeadPosition();
	ASSERT (pos);

	CString strName = searchNames.GetAt(pos);
	CKundenFilter::comparemode nMode = CKundenFilter::comparemode::isequal;

	// CaseSensitive wird von Filter nicht unterstützt
	if (bTeilwort) {
		if (bMustStartWith) {
			nMode = CKundenFilter::comparemode::begins;
		} else {
			nMode = CKundenFilter::comparemode::ispartof;
		}
	}

	f->Wort1 = strSuchbegriff;
	f->Field1 = strName;
	f->mode1 = nMode;
	searchNames.GetNext(pos);
	if (pos) {
		strName = searchNames.GetAt(pos);
		f->Wort2 = strSuchbegriff;
		f->Field2 = strName;
		f->mode2 = nMode;
		searchNames.GetNext(pos);
		if (pos) {
			strName = searchNames.GetAt(pos);
			f->Wort3 = strSuchbegriff;
			f->Field3 = strName;
			f->mode3 = nMode;
		}
	}
	
	m_pKundenFilterList->AddHead(f);
	AfxMessageBox("Der Filter wurde erfolgreich angelegt.", MB_ICONINFORMATION);
}

void CSuchen_Kunden::OnEnChangeSuchbegriff()
{
	UpdateData();
	m_strSuchfilterName = m_strSuchbegriff;
	UpdateData(FALSE);
}
