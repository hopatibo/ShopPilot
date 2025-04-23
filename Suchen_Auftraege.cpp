// Suchen_Auftraege.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "Suchen_Auftraege.h"

#include "catattrib.h"
#include "statobj.h"
#include ".\suchen_auftraege.h"
#include "mylists.h"


// CSuchen_Auftraege-Dialogfeld

IMPLEMENT_DYNAMIC(CSuchen_Auftraege, CDialog)
CSuchen_Auftraege::CSuchen_Auftraege(COrderItemList* pIn, COrderItemList* pOut, CWnd* pParent /*=NULL*/)
	: CDialog(CSuchen_Auftraege::IDD, pParent)
	, m_chkSubkatalog(BST_UNCHECKED)
	, m_chkHaendler(BST_UNCHECKED)
	, m_chkSessionid(BST_UNCHECKED)
	//, m_chkStatus(BST_UNCHECKED)
	, m_chkShippinginfo(BST_UNCHECKED)
	, m_chkBestellzeit(BST_UNCHECKED)
	, m_chkBestellnr(BST_UNCHECKED)
	, m_chkItemid(BST_UNCHECKED)
	//, m_chkItemlist1(BST_UNCHECKED)
	//, m_chkItemlist2(BST_UNCHECKED)
	//, m_chkItemmemo1(BST_UNCHECKED)
	//, m_chkItemmemo2(BST_UNCHECKED)
	//, m_chkAnzahl(BST_UNCHECKED)
	//, m_chkPreis(BST_UNCHECKED)
	//, m_chkStatusOitem(BST_UNCHECKED)
	, m_chkTeilwort(BST_CHECKED)
	, m_chkStartWith(BST_UNCHECKED)
	, m_chkCaseSensitive(BST_UNCHECKED)
	, m_strSuchbegriff("")
{
	m_pIn = pIn;
	m_pOut = pOut;
}

CSuchen_Auftraege::~CSuchen_Auftraege()
{
}

void CSuchen_Auftraege::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Check(pDX, IDC_CHK_SUBKATALOG, m_chkSubkatalog);
	DDX_Check(pDX, IDC_CHK_HAENDLER, m_chkHaendler);
	DDX_Check(pDX, IDC_CHK_SESSIONID, m_chkSessionid);
	//DDX_Check(pDX, IDC_CHK_STATUS, m_chkStatus);
	DDX_Check(pDX, IDC_CHK_SHIPPINGINFO, m_chkShippinginfo);
	DDX_Check(pDX, IDC_CHK_OTIME, m_chkBestellzeit);
	DDX_Check(pDX, IDC_CHK_ORDERNR, m_chkBestellnr);
	DDX_Check(pDX, IDC_CHK_ITEMID, m_chkItemid);
	//DDX_Check(pDX, IDC_CHK_LIST1, m_chkItemlist1);
	//DDX_Check(pDX, IDC_CHK_LIST2, m_chkItemlist2);
	//DDX_Check(pDX, IDC_CHK_ITEMMEMO1, m_chkItemmemo1);
	//DDX_Check(pDX, IDC_CHK_ITEMMEMO2, m_chkItemmemo2);
	//DDX_Check(pDX, IDC_CHK_COUNT, m_chkAnzahl);
	//DDX_Check(pDX, IDC_CHK_PRICE, m_chkPreis);
	//DDX_Check(pDX, IDC_CHK_STATUS2, m_chkStatusOitem);
	DDX_Check(pDX, IDC_CHK_TEILWORT, m_chkTeilwort);
	DDX_Check(pDX, IDC_CHK_STARTWITH, m_chkStartWith);
	DDX_Check(pDX, IDC_CHK_CASESENSITIVE, m_chkCaseSensitive);
	DDX_Text(pDX, IDC_SUCHBEGRIFF, m_strSuchbegriff);
	DDX_Control(pDX, IDC_USERDEFFIELD, m_ctrlBenutzerdef_order);
	DDX_Control(pDX, IDC_USERDEFFIELD2, m_ctrlBenutzerdef_oitem);
}


BEGIN_MESSAGE_MAP(CSuchen_Auftraege, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_CHK_TEILWORT, OnBnClickedChkTeilwort)
END_MESSAGE_MAP()

void CSuchen_Auftraege::DoSearch() {
	CWaitCursor w;
	UpdateData();
	BOOL bTeilwort = FALSE;
	BOOL bMustStartWith = FALSE;
	BOOL bCaseSensitive = FALSE;
	CStringList searchFieldsOrder, searchFieldsOitem;

	// Bestellungen
	if (m_chkSubkatalog == BST_CHECKED)		searchFieldsOrder.AddTail(CN_SUBCATID);
	if (m_chkHaendler == BST_CHECKED)		searchFieldsOrder.AddTail(CN_HAENDLER);
	//if (m_chkSessionid == BST_CHECKED)		searchFields.AddTail();
	//if (m_chkStatus == BST_CHECKED)			searchFieldsOrder.AddTail(CN_STATUS);
	if (m_chkShippinginfo == BST_CHECKED)	searchFieldsOrder.AddTail(CN_TRACKINGCODE);
	if (m_chkBestellzeit == BST_CHECKED)	searchFieldsOrder.AddTail(CN_ORDERDATE);
	if (m_chkBestellnr == BST_CHECKED)		searchFieldsOrder.AddTail(CN_ORDERNR);
	// Benutzerdef. Felder
	int nSelBenutzerdef = m_ctrlBenutzerdef_order.GetCurSel();
	if (nSelBenutzerdef > 0) {
		CString strBenutzerdef = "";
		m_ctrlBenutzerdef_order.GetLBText(nSelBenutzerdef, strBenutzerdef);
		searchFieldsOrder.AddTail(strBenutzerdef);
	}

	// Bestellpositionen
	if (m_chkItemid == BST_CHECKED)			searchFieldsOitem.AddTail(CN_OITEM_ITEMID);
	//if (m_chkItemlist1 == BST_CHECKED)		searchFieldsOitem.AddTail(CN_OITEM_ITEMLIST1);
	//if (m_chkItemlist2 == BST_CHECKED)		searchFieldsOitem.AddTail(CN_OITEM_ITEMLIST2);
	//if (m_chkItemmemo1 == BST_CHECKED)		searchFieldsOitem.AddTail(CN_OITEM_ITEMMEMO1);
	//if (m_chkItemmemo2 == BST_CHECKED)		searchFieldsOitem.AddTail(CN_OITEM_ITEMMEMO2);
	//if (m_chkAnzahl == BST_CHECKED)			searchFieldsOitem.AddTail(CN_OITEM_COUNT);
	//if (m_chkPreis == BST_CHECKED)			searchFieldsOitem.AddTail(CN_OITEM_PRICE);
	//if (m_chkStatusOitem == BST_CHECKED)	searchFieldsOitem.AddTail(CN_OITEM_STATUS);
	// Benutzerdef. Felder
	nSelBenutzerdef = m_ctrlBenutzerdef_oitem.GetCurSel();
	if (nSelBenutzerdef > 0) {
		CString strBenutzerdef = "";
		m_ctrlBenutzerdef_oitem.GetLBText(nSelBenutzerdef, strBenutzerdef);
		searchFieldsOitem.AddTail(strBenutzerdef);
	}

	// Sinnvolle Suchoptionen?
	if (m_strSuchbegriff == "") return;
	if (searchFieldsOrder.IsEmpty() && searchFieldsOitem.IsEmpty()) return;

	if (m_chkTeilwort == BST_CHECKED) {
		bTeilwort = TRUE;
		if (m_chkStartWith == BST_CHECKED) 
			bMustStartWith = TRUE;
	}

	if (m_chkCaseSensitive == BST_CHECKED) bCaseSensitive = TRUE;

	POSITION pos = m_pIn->GetHeadPosition();
	while (pos) {
		COrderItem* pOrder = m_pIn->GetAt(pos);
		BOOL bFound = FALSE;

		if (!searchFieldsOrder.IsEmpty()) {
			// Bestellung durchsuchen
			if (pOrder->MatchDatabyDBName(m_strSuchbegriff, &searchFieldsOrder, bCaseSensitive, bTeilwort, bMustStartWith)) {
				bFound = TRUE;
			}
		}

		// Felder zur Suche in Bestellpos. angegeben und Bestellung noch nicht gefunden...
		if (!bFound && !searchFieldsOitem.IsEmpty()) {
			// Dann Bestellpos. durchsuchen
			POSITION pos = pOrder->mylist.GetHeadPosition();
			while (pos) {
				COrderList* pOitem = pOrder->mylist.GetAt(pos);
				if (pOitem->MatchDatabyDBName(m_strSuchbegriff, &searchFieldsOitem, bCaseSensitive, bTeilwort, bMustStartWith)) {
					TRACE("matched in OITEM\n");
					bFound = TRUE;
					break;
				}
				pOrder->mylist.GetNext(pos);
			}
		}
		
		if (bFound) {
			m_pOut->AddTail(pOrder);
			TRACE("order MATCHED: %i\n", pOrder->GetOrderNr());
		} else {
			TRACE("order did not match: %i\n", pOrder->GetOrderNr());
		}

		m_pIn->GetNext(pos);
	}
}

// CSuchen_Auftraege-Meldungshandler

void CSuchen_Auftraege::OnBnClickedOk()
{
	DoSearch();
	OnOK();
}

BOOL CSuchen_Auftraege::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Bestellungen
	m_ctrlBenutzerdef_order.AddString("");
	POSITION pos = COrderItem::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName *pAtt = COrderItem::extra_attrib_name.GetAt(pos);
		if (pAtt->datatype < CCatAttribName::BDD_MAX)
			m_ctrlBenutzerdef_order.AddString(pAtt->name);
		COrderItem::extra_attrib_name.GetNext(pos);
	}

	// Bestellpositionen
	m_ctrlBenutzerdef_oitem.AddString("");
	pos = COrderList::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName *pAtt = COrderList::extra_attrib_name.GetAt(pos);
		if (pAtt->datatype < CCatAttribName::BDD_MAX)
			m_ctrlBenutzerdef_oitem.AddString(pAtt->name);
		COrderList::extra_attrib_name.GetNext(pos);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}
void CSuchen_Auftraege::OnBnClickedChkTeilwort()
{
	UpdateData();
	if (m_chkTeilwort == BST_UNCHECKED) m_chkStartWith = BST_UNCHECKED;
	GetDlgItem(IDC_CHK_STARTWITH)->EnableWindow((m_chkTeilwort == BST_CHECKED));
	UpdateData(FALSE);
}
