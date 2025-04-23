// AdmUser.h: Schnittstelle für die Klasse CAdmUser.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ADMUSER_H__706545C4_92BC_47C3_A84E_3A511F280502__INCLUDED_)
#define AFX_ADMUSER_H__706545C4_92BC_47C3_A84E_3A511F280502__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define ADMSCHEMA 1

#define USERCLASS_AD 0
#define USERCLASS_CM 1
#define USERCLASS_OM 2
#define USERCLASS_GM 3
#define USERCLASS_OP 4

#define	CLASS_admin	 	       0x0001
#define	CLASS_catalog_manager  0x0002
#define	CLASS_order_manager	   0x0004
#define	CLASS_general_manager  0x0008
#define	CLASS_soperator_user   0x0010

class CAdmUser : public CObject  
{
public:
	CAdmUser();
	CAdmUser(CAdmUser* pUser);
	virtual ~CAdmUser();
protected:
	DECLARE_SERIAL(CAdmUser)

public:
	bool HasGroup(unsigned int r);
	CString Decrypt(CString p);
	CString Encrypt(CString p);
	virtual void Serialize( CArchive& ar );
	
	int			groups;
	CString		user;
	CString		password;
	CString		email;


// reserved for future use
	int	dummy1;
	int	dummy2;
	BOOL dummy3;
	BOOL dummy4;
	CString dummy5;
	CString dummy6;
};

#endif // !defined(AFX_ADMUSER_H__706545C4_92BC_47C3_A84E_3A511F280502__INCLUDED_)
