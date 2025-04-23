#pragma once


// CDevTools-Dialogfeld
namespace DevTools {
	namespace Const {
		const CString constSettingsfilename = "setup.ini";
	}
}

class CDevTools : public CDialog
{
	DECLARE_DYNAMIC(CDevTools)

public:
	
	CDevTools(CIstoolDoc* pDoc, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CDevTools();

	BOOL LoadSettingsFile(CString filename);

// Dialogfelddaten
	enum { IDD = IDD_DEVTOOLS };

protected:
	CIstoolDoc* m_pDoc;

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedBtnSettingsLoad();
	afx_msg void OnBnClickedBtnSettingsSave();
	BOOL useSetting(CString name, CString val);
	afx_msg void OnBnClickedUnix();
	afx_msg void OnBnClickedSpsess();
	afx_msg void OnEnChangeEdit1();
	__int64 m_time;
	CString m_zeitdatum;
	void ShowSettingsBox(CString msg = "");
	CString m_conlocal;
	CString m_conremote;
	CString m_conimport;

	afx_msg void OnBnClickedDriverconnectLocal();
	afx_msg void OnBnClickedDriverconnectRemote();
	afx_msg void OnBnClickedDriverconnectImport();
	afx_msg void OnBnClickedBtnExecintfunc();
	static void dumpItemExroots(CString callingFunc);
	afx_msg void OnBnClickedBtnExportExtfiles();
	afx_msg void OnBnClickedBtnExecSql();
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnCreateTableStaticurls();
	afx_msg void OnBnClickedBtnSbmrwStoresettings();
	afx_msg void OnBnClickedBtnSave();
	afx_msg void OnBnClickedBtnResetStructchangedOffline();
	afx_msg void OnBnClickedBtnResetStructchangedOnline();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedBtnDecryptOrderline();
};


