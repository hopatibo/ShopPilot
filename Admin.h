// Admin.h: Schnittstelle für die Klasse CAdmin.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ADMIN_H__D474D583_59A6_4252_9723_8DE4831E7FC6__INCLUDED_)
#define AFX_ADMIN_H__D474D583_59A6_4252_9723_8DE4831E7FC6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define PRIVFILE "\\sp-privileges.is2";

class CAdmUser;

class CAdmin : public CObject  
{
public:
	CAdmin();
	virtual ~CAdmin();

	enum privclass {
		admin	 	    =0x0001,
		catalog_manager	=0x0002,
		order_manager	=0x0004,
		general_manager =0x0008,
		soperator		=0x0010
	};

	CString GetFilenames(CString PathName);
	BOOL RegisterUser();
	BOOL UnRegisterUser();
	BOOL OperationAllowed(privclass op);
	BOOL ExclusiveOpenAllowed();
	CTypedPtrList < CObList, CAdmUser*> users;

	CString userstring;

private:
	CString LockFile;
	CString OldLockFile;
	BOOL LockFileChanged;

	CString ProjectDir;

};

#endif // !defined(AFX_ADMIN_H__D474D583_59A6_4252_9723_8DE4831E7FC6__INCLUDED_)
