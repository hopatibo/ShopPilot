// StaticBuilderPage3.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "catattrib.h"
#include "shop.h"
#include "staticbuilder.h"
#include "staticbuildersheet.h"
#include "StaticBuilderPage3.h"
#include ".\staticbuilderpage3.h"
#include "util.h"

// CStaticBuilderPage3-Dialogfeld

IMPLEMENT_DYNAMIC(CStaticBuilderPage3, CPropertyPage)
CStaticBuilderPage3::CStaticBuilderPage3()
	: CPropertyPage(CStaticBuilderPage3::IDD)
{
	
}

CStaticBuilderPage3::~CStaticBuilderPage3()
{
}

void CStaticBuilderPage3::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_HAENDLER, m_comboHaendler);
	DDX_Control(pDX, IDC_LIST_OVERVIEW, m_ctrlOverview);
}


BEGIN_MESSAGE_MAP(CStaticBuilderPage3, CPropertyPage)
	ON_NOTIFY(NM_RCLICK, IDC_LIST_OVERVIEW, OnNMRclickListOverview)
END_MESSAGE_MAP()


// CStaticBuilderPage3-Meldungshandler

void CStaticBuilderPage3::OnOK()
{
	int iSel = m_comboHaendler.GetCurSel();
	m_nSelectedMerch = m_comboHaendler.GetItemData(iSel);
	
	CPropertyPage::OnOK();
}

BOOL CStaticBuilderPage3::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	m_ctrlOverview.ModifyStyle(0, LVS_SHOWSELALWAYS);
	m_ctrlOverview.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_FLATSB);

	if (pISTOOLDOC->m_shop.CatalogOnServerAsym.GetLength() && !CUtil::IsStaticBuilderMDRegistered()) {
		// Geht nicht!
		// Bei asymmetrischen Verzeichnissen darf nur der normale SB verwendet werden!
		// AUSNAHME: MD-Version
		m_comboHaendler.ShowWindow(SW_HIDE);
		GetDlgItem(IDC_ERROR)->SetWindowText("Der Static Builder MD kann nicht bei asymmetrischen Verzeichnisstrukturen verwendet werden!");
		GetDlgItem(IDC_ERROR)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_LIST_OVERVIEW)->EnableWindow(FALSE);
		((CStaticBuilderSheet*)this->GetParent())->GetDlgItem(IDOK)->EnableWindow(FALSE);
	}

	BOOL bDirFieldFound = FALSE;
	BOOL bDomainFieldFound = FALSE;
	POSITION pos = CHaendlerData::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName* can = CHaendlerData::extra_attrib_name.GetAt(pos);
		if (can->name == "XSTATICDIR") {
			bDirFieldFound = TRUE;
		} else if (can->name == "XDOMAIN") {
			bDomainFieldFound = TRUE;
		}

		CHaendlerData::extra_attrib_name.GetNext(pos);
	}

	if (!bDirFieldFound || !bDomainFieldFound) {
		CString errDir = "";
		CString errDomain = "";
		if (!bDirFieldFound) errDir = "Das benutzerdefinierte Feld 'XSTATICDIR' wurde nicht gefunden!";
		if (!bDomainFieldFound) errDomain = "Das benutzerdefinierte Feld 'XDOMAIN' wurde nicht gefunden!";
		if (!bDomainFieldFound && !bDirFieldFound) errDir += "\n";
		// Feld ist noch nicht angelegt.
		m_comboHaendler.ShowWindow(SW_HIDE);
		GetDlgItem(IDC_ERROR)->SetWindowText(errDir + errDomain);
		GetDlgItem(IDC_ERROR)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_LIST_OVERVIEW)->EnableWindow(FALSE);
		((CStaticBuilderSheet*)this->GetParent())->GetDlgItem(IDOK)->EnableWindow(FALSE);
	} else {
		BOOL bValidDir = FALSE;
		m_comboHaendler.InsertString(0, "Alle Händler");
		m_comboHaendler.SetItemData(0, -1);

		m_comboHaendler.InsertString(1, "Standard-Händler");
		m_comboHaendler.SetItemData(1, 0);

		// XSTATICDIR alle Händler ausgeben (sofern angegeben)
		pos = pISTOOLDOC->myhaendlerlist.GetHeadPosition();
		while (pos) {
			CHaendlerData* p = pISTOOLDOC->myhaendlerlist.GetAt(pos);
	
			CString hid = p->Gethid();
			CString staticdir = p->GetDatabyName("XSTATICDIR");
			CString domain = p->GetDatabyName("XDOMAIN");
			if ((staticdir != "") && (domain != "")) {
				bValidDir = TRUE;
				int nIndex = m_comboHaendler.InsertString(-1, hid + " - " + p->Gethname());
				m_comboHaendler.SetItemData(nIndex, atoi(hid));
			}
	
			pISTOOLDOC->myhaendlerlist.GetNext(pos);
		}

		if (!bValidDir) {
			// Bei keinem Händler ist ein Verzeichnis eingetragen
			m_comboHaendler.ShowWindow(SW_HIDE);
			GetDlgItem(IDC_ERROR)->SetWindowText("Es ist für keinen Händler eine gültige Domain sowie\nein gültiges Ausgabeverzeichnis angegeben.");
			GetDlgItem(IDC_ERROR)->ShowWindow(SW_SHOW);
			GetDlgItem(IDC_LIST_OVERVIEW)->EnableWindow(FALSE);
			((CStaticBuilderSheet*)this->GetParent())->GetDlgItem(IDOK)->EnableWindow(FALSE);
		} else {
			BOOL bSelected = FALSE;
			for (int i = 0; i < m_comboHaendler.GetCount(); i++) {
				int nId = m_comboHaendler.GetItemData(i);
				if (nId == m_nSelectedMerch) {
					m_comboHaendler.SetCurSel(i);
					bSelected = TRUE;
				}
			}

			if (!bSelected) {
				m_nSelectedMerch = 0; // 0 == Standardhändler
				m_comboHaendler.SetCurSel(1);
			}

			// Bisher waren alle Daten gültig: Ausgabe der URLs zum Copy&Paste
			{
				if (pISTOOLDOC->m_shop.m_pStaticBuilder) {
					CRect r;
					m_ctrlOverview.GetWindowRect(&r);
					m_ctrlOverview.InsertColumn(0, "Händler", LVCFMT_LEFT, r.Width() / 2);
					m_ctrlOverview.InsertColumn(1, "URL", LVCFMT_LEFT, r.Width() / 2 - 3);

					CStringList urls;
					CHaendlerDataList haendler;
					int entries = pISTOOLDOC->m_shop.m_pStaticBuilder->StartSBMD(urls, &haendler, TRUE);

					POSITION posu = urls.GetHeadPosition();
					POSITION posh = haendler.GetHeadPosition();
					int i = 0;

					while (posu) {
						CString url = urls.GetAt(posu);
						CHaendlerData* h = haendler.GetAt(posh);

						i = m_ctrlOverview.InsertItem(i, h->Gethid() + " - " + h->Gethname());
						m_ctrlOverview.SetItemText(i, 1, url);
						i++;

						urls.GetNext(posu);
						haendler.GetNext(posh);
					}

				} else {
					TRACE("m_shop.m_pStaticBuilder == NULL\n");
				}
			}
		}
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CStaticBuilderPage3::OnNMRclickListOverview(NMHDR *pNMHDR, LRESULT *pResult)
{
	CMenu popMenu;
 	popMenu.LoadMenu(IDR_CONTEXTMENU_SBURLS);
 	
 	CPoint posMouse,posMouseClient;
 	GetCursorPos(&posMouse);
 	posMouseClient = posMouse;
 	m_ctrlOverview.ScreenToClient(&posMouseClient);
 
 	// Select the item that is at the point myPoint.
 	UINT uFlags;
	
 	int iItem = m_ctrlOverview.HitTest(posMouseClient, &uFlags);

	if ((iItem >= 0) && (TVHT_ONITEM & uFlags)) {
		DWORD dwSel = popMenu.GetSubMenu(0)->TrackPopupMenuEx(TPM_LEFTALIGN | TPM_LEFTBUTTON | TPM_NONOTIFY | TPM_RETURNCMD, posMouse.x,posMouse.y, this, NULL);
		if (dwSel == ID__KOPIEREN) {
			CString url = m_ctrlOverview.GetItemText(iItem, 1);
			COleDataSource*	pSource = new COleDataSource();
			CSharedFile	sf(GMEM_MOVEABLE|GMEM_DDESHARE|GMEM_ZEROINIT);
			CString		text = _T(url);

			sf.Write(text, text.GetLength()); // You can write to the clipboard as you would to any CFile

			HGLOBAL hMem = sf.Detach();
			if (!hMem) return;
			pSource->CacheGlobalData(CF_TEXT, hMem);
			pSource->SetClipboard();
		}
	}
	

	*pResult = 0;
}
