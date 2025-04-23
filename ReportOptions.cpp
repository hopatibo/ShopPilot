// ReportOptions.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "ReportOptions.h"
#include ".\reportoptions.h"
#include "istooldoc.h"
#include "util.h"


// CReportOptions-Dialogfeld

IMPLEMENT_DYNAMIC(CReportOptions, CDialog)
CReportOptions::CReportOptions(CTime* pStart, CTime* pEnd, CTime* pMin, CTime *pMax, int* pHaendlerID, CWnd* pParent /*=NULL*/)
	: CDialog(CReportOptions::IDD, pParent)
{
	m_pStart = pStart;
	m_pEnd = pEnd;
	m_pMin = pMin;
	m_pMax = pMax;
	m_daystates_start = NULL;
	m_daystates_end = NULL;

	// Begrenzungen maximieren
	SYSTEMTIME stMin;
	SYSTEMTIME stMax;	
	m_pMin->GetAsSystemTime(stMin);
	m_pMax->GetAsSystemTime(stMax);

	stMin.wHour = 0;
	stMin.wMinute = 0;
	stMin.wSecond = 0;
	stMin.wMilliseconds = 0;
	
	stMax.wHour = 23;
	stMax.wMinute = 59;
	stMax.wSecond = 59;
	stMax.wMilliseconds = 999;

	*m_pMin = CTime(stMin);
	*m_pMax = CTime(stMax);

	m_pHaendlerID = pHaendlerID;
	*m_pHaendlerID = 0;
}

CReportOptions::~CReportOptions()
{
	if (m_daystates_end) delete m_daystates_end;
}

void CReportOptions::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MONTHCALENDAR1, m_ctrlDateStart);
	DDX_Control(pDX, IDC_MONTHCALENDAR2, m_ctrlDateEnd);
	DDX_Control(pDX, IDC_COMBO_MERCH, m_ctrlComboMerch);
}


BEGIN_MESSAGE_MAP(CReportOptions, CDialog)
	ON_NOTIFY(MCN_SELECT, IDC_MONTHCALENDAR1, OnMcnSelectMonthcalendar1)
	ON_NOTIFY(MCN_GETDAYSTATE, IDC_MONTHCALENDAR2, OnMcnGetdaystateMonthcalendar2)
	ON_NOTIFY(MCN_GETDAYSTATE, IDC_MONTHCALENDAR1, OnMcnGetdaystateMonthcalendar1)
	ON_NOTIFY(MCN_SELCHANGE, IDC_MONTHCALENDAR1, OnMcnSelchangeMonthcalendar1)
	ON_NOTIFY(MCN_SELCHANGE, IDC_MONTHCALENDAR2, OnMcnSelchangeMonthcalendar2)
	ON_NOTIFY(MCN_SELECT, IDC_MONTHCALENDAR2, OnMcnSelectMonthcalendar2)
END_MESSAGE_MAP()


// CReportOptions-Meldungshandler

BOOL CReportOptions::OnInitDialog()
{
	CDialog::OnInitDialog();

	GetDlgItem(IDC_AVAILABLE)->SetWindowText("Es sind Daten verfügbar für den Zeitraum vom " + 
		m_pMin->Format("%d.%m.%y") + " bis " + m_pMax->Format("%d.%m.%y"));

	m_ctrlDateStart.SetRange(m_pMin, m_pMax);
	m_ctrlDateEnd.SetRange(m_pMin, m_pMax);

	m_ctrlDateEnd.SetCurSel(*m_pMax);

	CTimeSpan diff(7, 0, 0, 0);
	CTime tStart = *m_pMax-diff;

	if (tStart < *m_pMin) {
		tStart = *m_pMin;
	}

	m_ctrlDateStart.SetCurSel(tStart);

	m_ctrlComboMerch.InsertString(0, "(alle Händler zusammen)");
	m_ctrlComboMerch.SetItemData(0, 0); // 0 = alle

	m_ctrlComboMerch.InsertString(1, "(jeden Händler einzeln)");
	m_ctrlComboMerch.SetItemData(1, 1); // 1 = einzeln

	m_ctrlComboMerch.SetCurSel(0);
	if (CUtil::LicenseGetMultiDomain(pISTOOLDOC->m_shop.WebServer, pISTOOLDOC->m_shop.LicenseKey)) {
		POSITION pos = pISTOOLDOC->myhaendlerlist.GetHeadPosition();
		while (pos) {
			CHaendlerData* pMerch = pISTOOLDOC->myhaendlerlist.GetAt(pos);
			if (pMerch) {
				int index = m_ctrlComboMerch.AddString(pMerch->Gethid() + " - " + pMerch->Gethname());
				int merchid = atoi(pMerch->Gethid());
				m_ctrlComboMerch.SetItemData(index, merchid); // nur dieser Händler
			} 
			pISTOOLDOC->myhaendlerlist.GetNext(pos);
		}
		m_ctrlComboMerch.EnableWindow(TRUE);
	} else {
		m_ctrlComboMerch.EnableWindow(FALSE);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

// Linke und rechte Auswahl abgleichen, sodass immer gilt tLinks <= tRechts
void CReportOptions::OnMcnSelectMonthcalendar1(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMSELCHANGE pSelChange = reinterpret_cast<LPNMSELCHANGE>(pNMHDR);

	SYSTEMTIME leftSel = pSelChange->stSelStart;
	CTime tLeftSel(leftSel);
	m_ctrlDateEnd.SetRange(&tLeftSel, m_pMax);

	CTime sel;
	m_ctrlDateEnd.GetCurSel(sel);

	if (sel < tLeftSel) {
		m_ctrlDateEnd.SetCurSel(tLeftSel); 
	}
	
	*pResult = 0;
}

// Linke und rechte Auswahl abgleichen, sodass immer gilt tLinks <= tRechts
void CReportOptions::OnMcnSelectMonthcalendar2(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMSELCHANGE pSelChange = reinterpret_cast<LPNMSELCHANGE>(pNMHDR);
	
	SYSTEMTIME rightSel = pSelChange->stSelStart;
	CTime tRightSel(rightSel);
	m_ctrlDateStart.SetRange(m_pMin, &tRightSel);

	CTime sel;
	m_ctrlDateStart.GetCurSel(sel);

	if (sel > tRightSel) {
		m_ctrlDateStart.SetCurSel(tRightSel); 
	}

	*pResult = 0;
}

void CReportOptions::OnOK()
{
	m_ctrlDateStart.GetCurSel(*m_pStart);
	m_ctrlDateEnd.GetCurSel(*m_pEnd);

	// Zeitbereich maximieren um alle Passenden Aufträge zu erwischen
	SYSTEMTIME stMin;
	SYSTEMTIME stMax;	
	m_pStart->GetAsSystemTime(stMin);
	m_pEnd->GetAsSystemTime(stMax);

	stMin.wHour = 0;
	stMin.wMinute = 0;
	stMin.wSecond = 0;
	stMin.wMilliseconds = 0;
	
	stMax.wHour = 23;
	stMax.wMinute = 59;
	stMax.wSecond = 59;
	stMax.wMilliseconds = 999;

	*m_pStart = CTime(stMin);
	*m_pEnd = CTime(stMax);

	*m_pHaendlerID = m_ctrlComboMerch.GetItemData(m_ctrlComboMerch.GetCurSel());

	if (m_pEnd->GetTime() < m_pStart->GetTime()) {
		AfxMessageBox("Das Enddatum muss grösser oder gleich dem Anfangsdatum sein.");
		return;
	}

	CDialog::OnOK();
}

// Hervorheben der auswählbaren Daten
void CReportOptions::UpdateDaystates(LPMONTHDAYSTATE* ppDaystates, LPNMDAYSTATE pDayState) {
	// Wegen Caching des Ctrls muss das Array wohl immer 3 anstatt 1 Element beinhalten.
	if (*ppDaystates) delete *ppDaystates;
	*ppDaystates = new MONTHDAYSTATE[pDayState->cDayState];

	// Start-Datum
	SYSTEMTIME stTest = pDayState->stStart;

	SYSTEMTIME stMin;
	SYSTEMTIME stMax;
	
	m_pMin->GetAsSystemTime(stMin);
	m_pMax->GetAsSystemTime(stMax);

	__time64_t t_min = m_pMin->GetTime();
	__time64_t t_max = m_pMax->GetTime();
	
	// Alle geforderten Monate abgleichen (normalerweise immer 3)
	for (int i = 0; i < pDayState->cDayState; i++) {
		(*ppDaystates)[i] = 0;
		
		// Nächster Monat
		SYSTEMTIME stTest = pDayState->stStart;
		stTest.wMonth = pDayState->stStart.wMonth + i;
		stTest.wDay = 1;

		// Jahreswechsel berücksichtigen
		if (stTest.wMonth >= 13) {
			stTest.wMonth -= 12;
			stTest.wYear = pDayState->stStart.wYear + 1;
		}
		
		// Tage des Monats durchlaufen und Flag dafür setzen
		for (int d = 0; d < 31; d++) {
			if (d) stTest.wDay++;
			CTime tTest(stTest);
			__time64_t t_test = tTest.GetTime();
			if (t_test <= t_max && t_test >= t_min) (*ppDaystates)[i] |= (0x00000001<<(d));
		}
		
	}
	
	pDayState->prgDayState = *ppDaystates;
}

void CReportOptions::OnMcnGetdaystateMonthcalendar1(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMDAYSTATE pDayState = reinterpret_cast<LPNMDAYSTATE>(pNMHDR);

	UpdateDaystates(&m_daystates_start, pDayState);

	*pResult = 0;
}

void CReportOptions::OnMcnGetdaystateMonthcalendar2(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMDAYSTATE pDayState = reinterpret_cast<LPNMDAYSTATE>(pNMHDR);

	UpdateDaystates(&m_daystates_end, pDayState);
	
	*pResult = 0;
}

// Prüfen, ob gewähltes Datum in gültigen Bereich liegt.
// Falls nicht Auswahl entsprechend korrigieren.
void CReportOptions::VerifyLimits(CMonthCalCtrl* pCtrl, SYSTEMTIME &stCheck) {
	CTime check(stCheck);

	__time64_t tMin = m_pMin->GetTime();
	__time64_t tMax = m_pMax->GetTime();
	__time64_t tCheck = check.GetTime();

	if (tCheck < tMin) {
		// Hochsetzen
		pCtrl->SetCurSel(*m_pMin);
	} else if (tCheck > tMax) {
		// Runtersetzen
		pCtrl->SetCurSel(*m_pMax);
	}
}

void CReportOptions::OnMcnSelchangeMonthcalendar1(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMSELCHANGE pSelChange = reinterpret_cast<LPNMSELCHANGE>(pNMHDR);
	
	VerifyLimits(&m_ctrlDateStart, pSelChange->stSelStart);

	*pResult = 0;
}

void CReportOptions::OnMcnSelchangeMonthcalendar2(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMSELCHANGE pSelChange = reinterpret_cast<LPNMSELCHANGE>(pNMHDR);
	
	VerifyLimits(&m_ctrlDateEnd, pSelChange->stSelStart);

	*pResult = 0;
}
