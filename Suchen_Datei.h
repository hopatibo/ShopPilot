#pragma once


// CSuchen_Datei-Dialogfeld

class CSuchen_Datei : public CDialog
{
	DECLARE_DYNAMIC(CSuchen_Datei)

public:
	CSuchen_Datei(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CSuchen_Datei();

// Dialogfelddaten
	enum { IDD = IDD_SUCHEN_DATEI };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnEnChangeDateiname();
	CString m_dateiname;
};
