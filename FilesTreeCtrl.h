#if !defined(AFX_FILESTREECTRL_H__0C22DA2B_D13C_4E45_9606_B4F8F7E58EE4__INCLUDED_)
#define AFX_FILESTREECTRL_H__0C22DA2B_D13C_4E45_9606_B4F8F7E58EE4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FilesTreeCtrl.h : Header-Datei
//
/////////////////////////////////////////////////////////////////////////////
// Fenster CFilesTreeCtrl 
class CFileData {
public:
	CString filePath;
	UINT fileType;
	enum FILETYPE {
		FILETYPE_NONE		= 0,	// Sonstige Files
		FILETYPE_INT		= 1,	// CFileObj's
		FILETYPE_EXT		= 2,	// CExtFileObj's
		FILETYPE_IST		= 3,	// .ist-Datei
		FILETYPE_LOG		= 4,
		
		FILETYPE_DIRECTORY	= 99
	};
};

class CExtFileObj;
class CIstoolDoc;

class CItem;
class CItemEx;
class CPage;
class CHaendlerData;
class CFrame;
class CPageEx;

class CFilesTreeCtrl : public CTreeCtrl
{
// Konstruktion
public:
	CIstoolDoc* m_pDoc;
	typedef struct _TFileTreeItem {
		CString name;
		HTREEITEM hParent;
		CString fullName;
	} TFileTreeItem;

	CFilesTreeCtrl();
	
	

private:
	/*class CCompareDirs: public CObject {	// Klasse zur Übergabe an
	public:									// die Compare Funktion
		CString *s1, *s2;
		CObList *pList;
	};*/

public:
	BOOL m_bFirstStart;
	CObList* m_pDataList;
// Operationen
public:
	virtual BOOL Expand( HTREEITEM hItem, UINT nCode );
	void ShowTree(HTREEITEM hStart = NULL);
	CString GetFilePath(HTREEITEM ht);
	BOOL IsExtFileObj(CString str);
	BOOL IsFileObj(CString str);
	void BuildFileTree(HTREEITEM hParent, CString dir, CList<TFileTreeItem,TFileTreeItem>* pList);
	void TreeMake(CString dir, void (*func) (CString, CIstoolDoc*));
// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CFilesTreeCtrl)
	public:
	//}}AFX_VIRTUAL

// Implementierung
public:
	void ClearDataList();
	virtual ~CFilesTreeCtrl();
	void Refresh();

	void FindObjWithFile(CString toSearch);
	CFileData* GetSelectedFile();
	

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CFilesTreeCtrl)
	afx_msg void OnFilesEdit();
	afx_msg void OnFilesDelete();
	afx_msg void OnFilesSearch();
	afx_msg void OnUpdatePreview();
	afx_msg void OnAddToExtFiles();
	afx_msg void OnRemFromExtFiles();
	afx_msg void OnFileProps();
	afx_msg void OnRclick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnClick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchanged(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDblclk(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnItemexpanded(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnItemexpanding(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
public:
	// ext muss von einem . angeführt werden
	BOOL IsKnownFiletype(CString ext);
	BOOL IsViewableFiletype(CString ext);
	afx_msg void OnEditDelete();
	afx_msg void OnUpdateEditDelete(CCmdUI *pCmdUI);
	afx_msg void OnUpdateFilesDelete(CCmdUI *pCmdUI);
	afx_msg void OnFilesPerFtpaufServer();
	afx_msg void OnUpdateFilesPerFtpaufServer(CCmdUI *pCmdUI);

	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnFilesRemextfileTree();
	afx_msg void OnUpdateFilesRemextfileTree(CCmdUI *pCmdUI);
	afx_msg void OnFilesAddextfileTree();
	afx_msg void OnUpdateFilesAddextfileTree(CCmdUI *pCmdUI);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_FILESTREECTRL_H__0C22DA2B_D13C_4E45_9606_B4F8F7E58EE4__INCLUDED_
