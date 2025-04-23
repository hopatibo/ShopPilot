// GraphikObj.h: Schnittstelle für die Klasse CGraphikObj.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_GRAPHIKOBJ_H__B936FD23_CACF_4D2B_A42B_79A6EF0673B4__INCLUDED_)
#define AFX_GRAPHIKOBJ_H__B936FD23_CACF_4D2B_A42B_79A6EF0673B4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//class CSeite;
#ifndef VF_VFGRAPHIKOBJ_H_GELADEN
#define VF_VFGRAPHIKOBJ_H_GELADEN

class CVFGraphikObj : public CObject
{
	DECLARE_SERIAL(CVFGraphikObj)
public:
	void Serialize(CArchive& ar); 
	CObject* m_pPrevSeite;
	void SetSelected(BOOL Selektiert);
	BOOL IsSelected();
	BOOL m_IsSelected;
	CPoint m_Punkt2;
	CPoint m_Punkt1;
	CVFGraphikObj();
	virtual ~CVFGraphikObj();

};
#endif
#endif // !defined(AFX_GRAPHIKOBJ_H__B936FD23_CACF_4D2B_A42B_79A6EF0673B4__INCLUDED_)
