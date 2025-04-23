#pragma once
#include "afxdtctl.h"
#include "afxwin.h"


// CReportOptions-Dialogfeld

class CReportOptions : public CDialog
{
	DECLARE_DYNAMIC(CReportOptions)

public:
	/// Konstruktor 
	/** 
		@param *pStart	Ausgabe des gewählten Startdatums
		@param *pEnd	Ausgabe des gewählten Enddatums
		@param *pMin	Untergrenze für Bericht. Von diesem Zeitpunkt ab gibt es Statistikdaten
		@param *pMax	Obergrenze für Bericht. Bis zu diesem Zeitpunkt gibt es Statistikdaten
	*/
	CReportOptions(CTime* pStart, CTime* pEnd, CTime* pMin, CTime *pMax, int* pHaendlerID, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CReportOptions();

	CTime* m_pStart;
	CTime* m_pEnd;
	CTime* m_pMin;
	CTime* m_pMax;
	int*   m_pHaendlerID;

	LPMONTHDAYSTATE m_daystates_start;
	LPMONTHDAYSTATE m_daystates_end;

private: 
	void VerifyLimits(CMonthCalCtrl* pCtrl, SYSTEMTIME &stCheck);
	void UpdateDaystates(LPMONTHDAYSTATE* ppDaystates, LPNMDAYSTATE pDayState);

public:
// Dialogfelddaten
	enum { IDD = IDD_REPORT_OPTIONS };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CMonthCalCtrl m_ctrlDateStart;
	CMonthCalCtrl m_ctrlDateEnd;
	virtual BOOL OnInitDialog();
	afx_msg void OnMcnSelectMonthcalendar1(NMHDR *pNMHDR, LRESULT *pResult);
protected:
	virtual void OnOK();
public:
	afx_msg void OnMcnGetdaystateMonthcalendar2(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnMcnGetdaystateMonthcalendar1(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnMcnSelchangeMonthcalendar1(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnMcnSelchangeMonthcalendar2(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnMcnSelectMonthcalendar2(NMHDR *pNMHDR, LRESULT *pResult);
	CComboBox m_ctrlComboMerch;
};
