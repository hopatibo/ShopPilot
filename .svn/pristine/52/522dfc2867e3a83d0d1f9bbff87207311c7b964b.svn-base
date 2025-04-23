#pragma once

#include "waehrung.h"
#include "afxwin.h"

// CWaehrungenDlg-Dialogfeld
class CShop;
class CWaehrungXMLFactors;
class CWaehrungenDlg : public CDialog
{
	DECLARE_DYNAMIC(CWaehrungenDlg)

public:
	CWaehrungenDlg(CShop* pShop, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CWaehrungenDlg();
	void FillListbox(int selItem);
	int InsertWaehrung(CWaehrung* pw, int index);
	int index;
	CShop* m_pShop;
	CWaehrungXMLFactors* m_pEZBFactors;

// Dialogfelddaten
	enum { IDD = IDD_WAEHRUNGLIST };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_alternatives;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBearbeiten();
	afx_msg void OnNeu();
	afx_msg void OnLoeschen();
	afx_msg void OnZahlart();
	//afx_msg void OnSelchangeWaehrung();
	afx_msg void OnGoauf();
	afx_msg void OnGoab();
	afx_msg void OnPaint();
	afx_msg void OnLvnItemchangedListAlternatives(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSelchangeWaehrungen();
	afx_msg void OnBnClickedIDAendern();
	CComboBox m_comboHaupt;
	afx_msg void OnCbnSelchangeHaupt();
	CString m_strHaupt;
	afx_msg void OnBnClickedBtnUpdatefactors();
	BOOL m_bAutoupdate;
};
