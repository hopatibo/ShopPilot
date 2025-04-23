// FilterObj.h: Schnittstelle für die Klasse CKundenFilter.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_FILTEROBJ_H__50754F32_804C_407E_827F_268D6CF2C1E4__INCLUDED_)
#define AFX_FILTEROBJ_H__50754F32_804C_407E_827F_268D6CF2C1E4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CUserData;

class CKundenFilter : public CObject  
{
public:
	CKundenFilter();
	virtual ~CKundenFilter();
	virtual void Serialize( CArchive& ar );

protected:
	DECLARE_SERIAL( CKundenFilter )

public:
	CString name;

	CString Wort1,Field1;
	CString Wort2,Field2;
	CString Wort3,Field3;

	enum comparemode {
		inactive    = 0,
		isequal     = 1,
		isnotequal  = 2,
		ispartof    = 3,
		isnotpartof = 4,
		begins		= 5,
		empty		= 6,
		notempty    = 7,
		greater     = 8,
		less	    = 9,
	};


	enum opmode {
		and       = 0,
		or        = 1
	};

	comparemode mode1;
	comparemode mode2;
	comparemode mode3;
		
	opmode operation;

	BOOL dofilter(CUserData *u);
	BOOL FilterExe(CString val, CString pattern, comparemode mode);

};

#endif // !defined(AFX_FILTEROBJ_H__50754F32_804C_407E_827F_268D6CF2C1E4__INCLUDED_)
