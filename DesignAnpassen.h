
#pragma once

#include "stdafx.h"
#include "resource.h"

class type_value :public CObject {
	public:
	CString type;    
	CString value;
	CString varname;
	CString path; //in which file
	CString description;  //for what is it used
};


typedef int (__cdecl *GENERICCOMPAREFN)(const void * a, const void * b);
typedef int (__cdecl *TYPEVALUECOMPAREFN)(const type_value * a, const type_value * b);



// DesignAnpassen-Dialogfeld
class DesignAnpassen : public CDialog
{
	DECLARE_DYNAMIC(DesignAnpassen)

public:
	DesignAnpassen(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~DesignAnpassen();
	virtual BOOL OnInitDialog();

// Dialogfelddaten
	enum { IDD = IDD_DIALOG_DESIGN_ANPassen };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
	static int __cdecl Compare_for_Sorting(const void  *a ,const void *b);

public:
	CMFCPropertyGridCtrl m_wndPropList;
	CStatic m_wndPropListLocation;
	BOOL m_bDescrArea;
	BOOL m_bDotNetLook;
	BOOL m_bHeader;
	BOOL m_bMarkSortedColumn;
	BOOL m_bColor;
	BOOL m_bModifyFont;
	BOOL m_bPropListCustomColors;
	BOOL m_bPropListCategorized;
	BOOL m_bShowDragContext;
	BOOL m_bMarkChanged;
	BOOL m_bHideFontProps;

	CMFCPropertyGridProperty* pGroupFont;
	CMapStringToOb key_property_data;
	int parse_stile(void);
	int update_stile(void);
	void make_color_property(CMFCPropertyGridProperty* group, CString key,CString value, CString description);
	void make_font_property(CMFCPropertyGridProperty* group, CString key,CString value, CString description);
	void make_number_property(CMFCPropertyGridProperty* group, CString key,CString value, CString description);
	CString ReverseColor(CString in);

	BOOLEAN get_value_after_token(CString line, CString token, CString &value, CString &description );
	BOOLEAN insert_value_after_token(CString& line, CString token, CString value);

	CStringList pathnames;

	afx_msg void OnBnClickedOk();

};
