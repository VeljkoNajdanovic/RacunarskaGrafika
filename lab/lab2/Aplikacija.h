
// Aplikacija.h : main header file for the Aplikacija application
//
#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"       // main symbols


// CAplikacijaApp:
// See Aplikacija.cpp for the implementation of this class
//

class CAplikacijaApp : public CWinApp
{
public:
	CAplikacijaApp() noexcept;


// Overrides
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// Implementation
	UINT  m_nAppLook;
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern CAplikacijaApp theApp;
