// OrderPageStatus.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OrderPageStatus.h"
#include ".\orderpagestatus.h"
#include "istooldoc.h"
#include "statobj.h"
#include "ordersheet.h"
#include "OrderItemInfo.h"


// COrderPageStatus-Dialogfeld

IMPLEMENT_DYNAMIC(COrderPageStatus, CPropertyPage)
COrderPageStatus::COrderPageStatus()
	: CPropertyPageExt(COrderPageStatus::IDD)
	, m_ps(NULL)
	, m_iOrdernr(0)
{
	m_ps = NULL;
	m_iEnabled = CPropertyPageExt::enable::EnableAllButCombo;
}

COrderPageStatus::~COrderPageStatus()
{
}

void COrderPageStatus::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_STATUS, m_comboStatus);
	DDX_Text(pDX, IDC_EDIT_TRACKINGCODE, m_strTrackingcode);
	DDX_Text(pDX, IDC_EDIT_ORDERNR, m_iOrdernr);
	DDV_MinMaxInt(pDX, m_iOrdernr, 0, 999999999);
}


BEGIN_MESSAGE_MAP(COrderPageStatus, CPropertyPage)
	ON_CBN_SELCHANGE(IDC_COMBO_STATUS, OnCbnSelchangeComboStatus)
	ON_WM_CREATE()
	ON_EN_CHANGE(IDC_EDIT_TRACKINGCODE, OnEnChangeEditTrackingcode)
	ON_CBN_SELENDOK(IDC_COMBO_STATUS, OnCbnSelendokComboStatus)
	ON_EN_CHANGE(IDC_EDIT_ORDERNR, OnEnChangeEditOrdernr)
END_MESSAGE_MAP()


// COrderPageStatus-Meldungshandler

void COrderPageStatus::BuildComboBox(void)
{
	COrderItem* o = m_ps->m_pOrder;
	CIstoolDoc* d = m_ps->m_pDoc;

	if (!o) return;
	if (!d) ASSERT(0);

	m_comboStatus.ResetContent();

	m_comboStatus.SetCurSel(-1);

	// Box f¸r Bestellstatus f¸llen
	POSITION l = d->myalists.GetHeadPosition();
	while (l) { 
		CAList* pl = d->myalists.GetAt(l);
		CString list = pl->GetIdNr();
		if (list.CompareNoCase("xorderstatus") == 0) {
			CString states = pl->GetDescription();
			int ipos = states.Find(",");
			while (ipos != -1) {	// Eintr‰ge lesen (kommagetrennt)
				CString entry = states.Left(ipos);
				states.Delete(0, ipos+1);
				m_comboStatus.AddString(entry);
				ipos = states.Find(",");
			}
			if (!states.IsEmpty()) { // Letzten Eintrag auslesen
				m_comboStatus.AddString(states);
			}
			break;
		}
		d->myalists.GetNext(l);
	}

	ASSERT(m_comboStatus.GetCount() > 0);
	int iSel = m_ps->m_pOrder->status;
	//ASSERT(m_comboStatus.GetCount() >= iSel);
	if (m_comboStatus.GetCount() < iSel) {	// Wenn Wert zu hoch -> Werte bis iSel anh‰ngen
#ifdef _DEBUG
		AfxMessageBox("DEBUG: Wert f¸r Bestellstatus hˆher wie definiert!");
#endif
		int iEntrys = m_comboStatus.GetCount();
		CAList* pl = d->myalists.GetAt(l);
		CString states = pl->GetDescription();
		for (int i = iEntrys + 1; i <= iSel; i++) {
			CString newEntry;
			newEntry.Format("%d", i);
			m_comboStatus.AddString(newEntry);
			states += "," + newEntry;
			if ((i == 100) && iSel > 100) {
				CString out;
				out.Format("Bestellstatus: %d zu gross!\nWert wird auf 100 gesetzt.", iSel);
				m_ps->m_pOrder->status = 100;
				AfxMessageBox(out);
				break;
			}
		} 
		pl->setDescription(states);
	}
	m_comboStatus.SetCurSel(iSel-1);
}

void COrderPageStatus::OnCbnSelchangeComboStatus()
{
	SetModified();
	// TODO: F¸gen Sie hier Ihren Kontrollbehandlungscode f¸r die Benachrichtigung ein.
}

BOOL COrderPageStatus::OnSetActive()
{
	return CPropertyPageExt::OnSetActive();
	CRect r1;
	GetWindowRect(&r1);
	ScreenToClient(&r1);
	CRect r2;
	m_pInfoWnd->GetWindowRect(&r2);
	ScreenToClient(&r2);
	
	if (m_ps) 
		if (m_ps->m_pOrder)
			m_pInfoWnd->UpdateFormData(m_ps->m_pOrder);
	
}

BOOL COrderPageStatus::Create(LPCTSTR lpszTemplateName, CWnd* pParentWnd)
{
	return CPropertyPageExt::Create(lpszTemplateName, pParentWnd);
}

int COrderPageStatus::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CPropertyPageExt::OnCreate(lpCreateStruct) == -1)
		return -1;

	m_pInfoWnd = new COrderItemInfo();
	m_pInfoWnd->Create(NULL, NULL, WS_VISIBLE | WS_BORDER, CRect(0, 0, 0, 0), this, 1);
	m_pInfoWnd->SetDocument(m_ps->m_pDoc);
	return 0;
}

void COrderPageStatus::ResizeCtrls(int width,int height)
{
	CWnd* d1 = GetDlgItem(IDC_COMBO_STATUS);
	ASSERT(d1);
	CRect pr;
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_EDIT_TRACKINGCODE);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	CRect wr;
	GetWindowRect(&wr);
	ScreenToClient(&wr);
	d1 = (CWnd*)m_pInfoWnd;
	ASSERT(d1);
	pr = CRect(10, 100, width - 20, wr.Height() - 10);
	d1->MoveWindow(&pr);
}

void COrderPageStatus::OnEnChangeEditTrackingcode()
{
	// TODO:  Falls dies ein RICHEDIT-Steuerelement ist, wird das Kontrollelement
	// diese Benachrichtigung nicht senden, es sei denn, Sie setzen den CPropertyPageExt::OnInitDialog() auﬂer Kraft.
	// Funktion und Aufruf CRichEditCtrl().SetEventMask()
	// mit dem ENM_CHANGE-Flag ORed in der Eingabe.

	SetModified();
}

void COrderPageStatus::OnCbnSelendokComboStatus()
{
	SetModified();
}

void COrderPageStatus::OnEnChangeEditOrdernr()
{
	// TODO:  Falls dies ein RICHEDIT-Steuerelement ist, wird das Kontrollelement
	// diese Benachrichtigung nicht senden, es sei denn, Sie setzen den CPropertyPageExt::OnInitDialog() auﬂer Kraft.
	// Funktion und Aufruf CRichEditCtrl().SetEventMask()
	// mit dem ENM_CHANGE-Flag ORed in der Eingabe.

	SetModified();
}
