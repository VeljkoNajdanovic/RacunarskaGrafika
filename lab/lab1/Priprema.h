
// Priprema.h : main header file for the Priprema application
//
#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"       // main symbols


// CPripremaApp:
// See Priprema.cpp for the implementation of this class
//

class CPripremaApp : public CWinApp
{
public:
	CPripremaApp() noexcept;


// Overrides
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// Implementation
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern CPripremaApp theApp;
