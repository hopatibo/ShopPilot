#pragma once


// CSuchen_Auftraege-Dialogfeld
class COrderItemList;

class CSuchen_Auftraege : public CDialog
{
	DECLARE_DYNAMIC(CSuchen_Auftraege)

public:
	CSuchen_Auftraege(COrderItemList* pIn, COrderItemList* pOut, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CSuchen_Auftraege();

	void DoSearch();

// Dialogfelddaten
	enum { IDD = IDD_SUCHEN_AUFTRAEGE };

protected:
	COrderItemList* m_pIn;
	COrderItemList* m_pOut;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	int m_chkSubkatalog;
	int m_chkHaendler;
	int m_chkSessionid;
	//int m_chkStatus;
	int m_chkShippinginfo;
	int m_chkBestellzeit;
	int m_chkBestellnr;
	int m_chkItemid;
	//int m_chkItemlist1;
	//int m_chkItemlist2;
	//int m_chkItemmemo1;
	//int m_chkItemmemo2;
	//int m_chkAnzahl;
	//int m_chkPreis;
	//int m_chkStatusOitem;
	int m_chkTeilwort;
	int m_chkStartWith;
	int m_chkCaseSensitive;
	CString m_strSuchbegriff;
	virtual BOOL OnInitDialog();
	CComboBox m_ctrlBenutzerdef_order;
	CComboBox m_ctrlBenutzerdef_oitem;
	afx_msg void OnBnClickedChkTeilwort();
};
