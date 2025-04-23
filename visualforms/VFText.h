// VFText.h: Schnittstelle für die Klasse CVFText.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_VFTEXT_H__973F8D7D_02EB_4C9B_AB5D_ACFD197CF621__INCLUDED_)
#define AFX_VFTEXT_H__973F8D7D_02EB_4C9B_AB5D_ACFD197CF621__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef VF_VFTEXT_H_GELADEN
#define VF_VFTEXT_H_GELADEN

#include "VFGraphikObj.h"

class CVFText: public CVFGraphikObj  
{
	DECLARE_SERIAL(CVFText)
public:
	CSize m_Diff;		// Punkt innerhalb des Text-Rechtecks der geklickt wurde
	void SetRightBottom(CPoint p);
	BOOL ClickedOnElementToResize(CPoint p);
	void MoveTo(CPoint p);
	BOOL ClickedOnElement(CPoint p);
	void Zeichne(CDC* pDC, CDC *pViewDC, BOOL ausg, int _den_);
	CString GetText();
	void SetText(CString text);
	CRect GetRect();
	void SetRect(CRect rect);
	void Serialize(CArchive& ar);
	
	
	CVFText();
	virtual ~CVFText();

private:
	CRect m_Rect;
	CString m_Text;
};
#endif
#endif // !defined(AFX_VFTEXT_H__973F8D7D_02EB_4C9B_AB5D_ACFD197CF621__INCLUDED_)
