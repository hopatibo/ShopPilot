#pragma once

#include "formviewex.h"
#include "resource.h"


class CHaendlerData;
class CHaendlerProp;
class CFlatListCtrl;
class CIstoolDoc;

class CIstoolRVMerch : public CFormViewEx
{
	DECLARE_DYNCREATE(CIstoolRVMerch)

protected:
	CToolTipCtrl m_tooltip;
	void AnnehmenSwitch();
	CIstoolRVMerch();           // Dynamische Erstellung verwendet geschützten Konstruktor
	virtual ~CIstoolRVMerch();

private:
	CFlatListCtrl* m_pfl;
	CFont m_font;
	LOGFONT m_lf;

public:
	CHaendlerData* m_save;
	CIstoolDoc* GetDocument();

	enum { IDD = IDD_ARTIKEL_OPTIONEN2 };
	CBitmapButton	m_prev;
	CBitmapButton	m_next;

	void SetButtonStatus(int iIndex = -1);
	BOOL m_bInitialPaint;			// Erstmaliges Zeichnen
	void ResizeNow();
	CHaendlerProp* UpdatePropSheet(CHaendlerData* order, int index=-1, int action = 0, CHaendlerData *save=NULL, CFlatListCtrl* flctrl = NULL);
	void DrawButtons();
	void SetTitle(CString title);
	void SaveSheet();

// Formulardaten
public:
	CHaendlerProp *m_pSheet;
	CString m_title;

	int m_index; //Zwischenspeicher
	int m_action; //Zwischenspeicher


#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void OnDraw(CDC* pDC);      // Überschrieben zum Zeichnen dieser Ansicht

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//{{AFX_MSG(CIstoolRVMerch)
		afx_msg int  OnCreate(LPCREATESTRUCT lpCreateStruct);
		afx_msg void OnSize(UINT nType, int cx, int cy);
		afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
		afx_msg void OnAbbrechen();
		afx_msg void OnAnnehmen();
	//}}AFX_MSG
public:
	afx_msg void OnNext();
	afx_msg void OnPrev();
	DECLARE_MESSAGE_MAP()
protected:
	
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	void ResetSheet(void);
};
