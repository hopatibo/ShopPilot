#pragma once
#include "afxwin.h"


// CSuchen_Kunden-Dialogfeld
class CUserDataList;
class CKundenFilterList;
class CSuchen_Kunden : public CDialog
{
	DECLARE_DYNAMIC(CSuchen_Kunden)

public:
	CSuchen_Kunden(CUserDataList* pIn, CUserDataList* pOut, CKundenFilterList *pKundenFilterList, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CSuchen_Kunden();

// Dialogfelddaten
	enum { IDD = IDD_SUCHEN_KUNDEN };

	void DoSearch();

protected:
	CUserDataList *m_pIn, *m_pOut;
	CKundenFilterList *m_pKundenFilterList;
	void getSearchParams(CString &strSuchbegriff, BOOL &bTeilwort, BOOL &bMustStartWith, BOOL &bCaseSensitive, CStringList &searchDBNames, CStringList &searchNames);
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	int m_chkFirma;
	int m_chkAnrede;
	int m_chkVorname;
	int m_chkName;
	int m_chkPLZ;
	int m_chkOrt;
	int m_chkStrasse;
	int m_chkLand;
	int m_chkTelefon;
	int m_chkFax;
	int m_chkEmail;
	int m_chkAnmerkung;
	int m_chkKundennummer;
	int m_chkTyp;
	int m_chkLogin;
	//int m_chkPasswort;
	//int m_chkRabatt;
	//int m_chkPreisfaktor;
	int m_chkSubkatalog;
	int m_chkHaendler;
	int m_chkTeilwort;
	int m_chkStartWith;
	int m_chkCaseSensitive;
	CString m_strSuchbegriff;
	virtual BOOL OnInitDialog();
	CComboBox m_ctrlBenutzerdef;
	afx_msg void OnBnClickedChkTeilwort();
	afx_msg void OnBnClickedBtnSaveasfilter();
	CString m_strSuchfilterName;
	afx_msg void OnEnChangeSuchbegriff();
};
