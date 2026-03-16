
// MonaLizaView.cpp : implementation of the CMonaLizaView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "MonaLiza.h"
#endif

#include "MonaLizaDoc.h"
#include "MonaLizaView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CMonaLizaView

IMPLEMENT_DYNCREATE(CMonaLizaView, CView)

BEGIN_MESSAGE_MAP(CMonaLizaView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// CMonaLizaView construction/destruction

CMonaLizaView::CMonaLizaView() noexcept
{
	// TODO: add construction code here
	part = new DImage * [3];
	for (int i = 0; i < 3; i++)
		part[i] = new DImage[3];


	part[0][0].Load(CString("11.bmp"));
	part[0][1].Load(CString("22.bmp"));
	part[0][2].Load(CString("33.bmp"));
	part[1][0].Load(CString("44.bmp"));
	part[1][1].Load(CString("55.bmp"));
	part[1][2].Load(CString("66.bmp"));
	part[2][0].Load(CString("77.bmp"));
	part[2][1].Load(CString("88.bmp"));
	part[2][2].Load(CString("99.bmp"));

	for (int i = 0; i < 3; i++)
		for (int j = 0; j < 3; j++)
			if (i == 1 && j == 1)
				MakeItRed(&part[i][j]); // nasa fja. Ovu boju slike mora menjas za lab  
			else
				MakeItGray(&part[i][j]); //u DImage klasi ne postoji ova fja kad skines sa cs-a

}

CMonaLizaView::~CMonaLizaView()
{
	for (int i = 0; i < 3; i++)
		delete[] part[i];
	delete[] part;
}

BOOL CMonaLizaView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}



// CMonaLizaView drawing

void CMonaLizaView::OnDraw(CDC* pDC)
{
	CMonaLizaDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: add draw code for native data here

	//Kreiramo MemDC u koji ce da se sve iscrtava
	CRect clientWindow;
	GetClientRect(&clientWindow);

	//Implementirati "Anti-Flicker" tj.eliminaciju treperenja koje nastaje usled osvežavanja prozora aplikacije.Ovo se postiže kreiranjem memorijskog DC-ja .....
	CDC* memDC = new CDC();
	memDC->CreateCompatibleDC(pDC);

	// (i odgovarajuće kompatibilne bitmape) na kome se vrši celokupno iscrtavanje
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(pDC, clientWindow.Width(), clientWindow.Height());

	int oldGMode = pDC->SetGraphicsMode(GM_ADVANCED); //da omogucim fancy transformacije

	//Trebace za lab
	//Uspravna Mona Liza:
	//Rotate(pDC, 90 /*stepeni*/, false /*uvek svuda false*/);
	//Translate(pDC, 0, -500, false);

	//Glava Mona lize ide na desno: 
	//Rotate(pDC, 180, false);
	//Translate(pDC, -500, -500, false);

	//Glava mona lize ide na dole:
	//Rotate(pDC, -90, false);
	//Translate(pDC, -500, 0, false);

	//crtamo celu sliku. Ne znam zasto nastaju bele "mrlje" na slici. Ako samo zemenim slike u komshin kod one se opet pojavljuju. Tkd msm da je do slika... 
	SetPuzzle(pDC, &bmp);

	//Ako zelis skroz lepo da bude, a ne bas legit(sto je ok za lab), zameni u SetPuzzle(memDC<->pDC,...)   i zakomentarisi MemDCTopDC()

	//... a zatim se sadržaj memorijskog DC-ja kopira pomoću BitBlt funkcije u DC glavnog prozora aplikacije.
	//MemDCTopDC(memDC, pDC);
	delete memDC;
}


// CMonaLizaView printing

BOOL CMonaLizaView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CMonaLizaView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CMonaLizaView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


void CMonaLizaView::Translate(CDC* pDC, float x, float y, bool rightMultiply)
{
	XFORM form =
	{
		1,
		0,
		0,
		1,
		x,
		y
	};
	pDC->ModifyWorldTransform(&form, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CMonaLizaView::Scale(CDC* pDC, float x, float y, bool rightMultiply)
{
	XFORM form =
	{
		x,
		0,
		0,
		y,
		0,
		0
	};
	pDC->ModifyWorldTransform(&form, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CMonaLizaView::Rotate(CDC* pDC, float angle, bool rightMultiply)
{
	XFORM form =
	{
		cosf(angle * stepAngle),
		sinf(angle * stepAngle),
		-sinf(angle * stepAngle),
		cosf(angle * stepAngle),
		0,
		0
	};
	pDC->ModifyWorldTransform(&form, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CMonaLizaView::Mirror(CDC* pDC, bool mx, bool my, bool rightMultiply)
{
	XFORM form =
	{
		mx ? -1 : 1,
		0,
		0,
		my ? -1 : 1,
		0,
		0
	};
	pDC->ModifyWorldTransform(&form, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CMonaLizaView::DrawGrid(CDC* memDC)
{
	CPen* pen = new CPen(PS_SOLID, 1, RGB(1, 1, 1));
	CPen* oldPen = memDC->SelectObject(pen);
	for (int p = 25; p <= 500; p = p + 25)
	{
		memDC->MoveTo(p, 0);
		memDC->LineTo(p, 500);
		memDC->MoveTo(0, p);
		memDC->LineTo(500, p);
	}
	memDC->SelectObject(oldPen);
	delete pen;
}

void CMonaLizaView::MakeItGray(DImage* img)
{
	unsigned char* pixelArray = img->GetDIBBits();
	DWORD sizeOfPicture = img->Width() * img->Height() * img->BPP();

	//Prvi piksel koji se smatra pozadinskim, za njega ne radimo aritmeticku sredinu
	//Zato sto postoji mogucnost da se pogodi nijansa sa nekim pikselom u slagalici
	//Pa bi deo imao providne piksele tamo gde ne treba

	int firstPixel[3];
	for (DWORD ptr = 0; ptr < sizeOfPicture; ptr += img->BPP())
	{
		int pixel = 0;
		bool bg = true;

		for (int i = 0; i < 3; i++)
		{
			if (ptr == 0)
				firstPixel[i] = pixelArray[i];
			else
				bg = (firstPixel[i] == pixelArray[ptr + i]) && bg;// nzm sto ovaj && bg, po mojoj logici moze i bez toga
			pixel += pixelArray[ptr + i]; //sabiramo da mi smo podelili sa 3.  18i slajd   
		}
		pixel /= 3; //dobijamo monohromatsku sliku, trebalo bi i 64 da se doda
		pixel += 64; //JER TAKO PISE U ZADATAKU 
		if (pixel > 255)
			pixel = 255;

		for (int i = 0; i < 3 && !bg; i++)
			pixelArray[ptr + i] = pixel;
	}
	img->Update();
}

void CMonaLizaView::MakeItBlue(DImage* img)
{
	unsigned char* pixelArray = img->GetDIBBits();  //CTRL + levi click na fju da bi video njen opis u DImage.h fajlu
	DWORD sizeOfPicture = img->Width() * img->Height() * img->BPP(); //BitsPerPixel. Moguce je da bude i 1bit kod crno-bele slike.

	//Prvi piksel koji se smatra pozadinskim, za njega ne radimo aritmeticku sredinu
	//Zato sto postoji mogucnost da se pogodi nijansa sa nekim pikselom u slagalici
	//Pa bi deo imao providne piksele tamo gde ne treba

	int firstPixel[3];  //RGB -> 3 bajta
	//prolazimo kroz celu sliku              pokazuje na sl bajt 
	for (DWORD ptr = 0; ptr < sizeOfPicture; ptr += img->BPP())
	{
		bool bg = true; //flag

		for (int i = 0; i < 3; i++)
		{
			if (ptr == 0) //ako ptr pokazue na pocetak odnosno 1. pixel
				firstPixel[i] = pixelArray[i]; //kopiraj vrednosti
			else                                          //&& bg ne mora da se pise
				bg = (firstPixel[i] == pixelArray[ptr + i]) && bg;  //bg = (ako je 1. pixel (pozadina) isto sto i neki drugi pixel) && true
			//bg = true. znaci taj pixel jeste pozadina 
		}


		for (int i = 0; i < 3 && !bg; i++)
		{	//[B=0,G=1,R=2] ukoliko zelis drugu boju/boje da sacuvas i =1,2       
			if (i == 0) //[R,G,B] , ali kad ga cita iz memorije ide [B,G,R] kao sto je reko antol. Taj bajt cuvamo, a ostale odbacujemo i nastace plava slika
				pixelArray[ptr + i] = pixelArray[ptr + i];
			else
				pixelArray[ptr + i] = 0;
		}
	}
	img->Update();  //Update-uje sa vrednostima iz pixelArray niza odnosno ptr-a
}

//kopiranje svega sa memDC na pDC. Zasto? zbog antiflickering.. pDC je skroz beo, a u memDC je nasa finalna nacrtana slika
void CMonaLizaView::MemDCTopDC(CDC* memDC, CDC* pDC)
{
	CRect clientWindow;
	GetClientRect(&clientWindow);  //dimenzije pravouganika \clienta u clientWindow
	//Kreiramo masku
	CBitmap mask;
	mask.CreateBitmap(clientWindow.Width(), clientWindow.Height(), 1, 1, NULL); // Pravljenje monohromatske bitmape
	CDC* dstDC = new CDC();
	dstDC->CreateCompatibleDC(memDC);
	dstDC->SelectObject(&mask);
	//Postavljamo memDC boje
	memDC->SetBkColor(RGB(0, 0, 0));
	memDC->SetTextColor(RGB(255, 255, 255)); //Sada je kod memDC-a Mona liza bela?????, a pozadina crna 
	//pravimo masku                                                                //COPY ili OR, svejedno
	dstDC->BitBlt(0, 0, clientWindow.Width(), clientWindow.Height(), memDC, 0, 0, SRCCOPY); //sve sa memDC je OR-ovano na masku. Background maske je beo,nastali content dstDC-a je crn . dstDC->mask 
	//Radimo pDC AND dstDC, da napravimo masku gde ce da bude iscrtano
	pDC->BitBlt(0, 0, clientWindow.Width(), clientWindow.Height(), dstDC, 0, 0, SRCAND); //pDC=sve belo  OR  memDC=(bg->beo i content->crn). Sad kod pDCa=(Crna mona liza sa belom pozadinom). Bukv se maska preslikava na pDC
	delete dstDC;
	//Crtamo sliku                                                                  //OR
	pDC->BitBlt(0, 0, clientWindow.Width(), clientWindow.Height(), memDC, 0, 0, SRCPAINT); //content sa memDC-a(crna pozadina, RGB mona liza)  OR   sa crnom mona lizom  =>   RGB mona liza sa bg bojom pDC-a. Odnosno dobijamo RGB Mona Lizu sa transparentnom pozadinom 
	//Nzm kako se napravi RGB mona liza kad smo stavili da je bela (kao npr sto smo stavili da je avionce da je belo u 27 slajd 1.linija), kao da nekako budu sacuvane boje... CU PITAM ANTOLA
}

void CMonaLizaView::MakeItRed(DImage* img)
{
	unsigned char* pixelArray = img->GetDIBBits();
	DWORD sizeOfPicture = img->Width() * img->Height() * img->BPP();


	int firstPixel[3];

	for (DWORD ptr = 0; ptr < sizeOfPicture; ptr += img->BPP())
	{
		bool bg = true;

		for (int i = 0; i < 3; i++)
		{
			if (ptr == 0)
				firstPixel[i] = pixelArray[i];
			else
				bg = (firstPixel[i] == pixelArray[ptr + i]) && bg;

		}


		for (int i = 0; i < 3 && !bg; i++)
		{     //[B,G,R]
			if (i == 2)
				pixelArray[ptr + i] = pixelArray[ptr + i];
			else
				pixelArray[ptr + i] = 0;
		}
	}
	img->Update();
}

void CMonaLizaView::DrawTransparent(CDC* pDC, DImage* img, int x, int y)
{
	//Kreiramo masku sa 1 bit po pikselu sto je monohromatska
	CBitmap mask;
	mask.CreateBitmap(img->Width(), img->Height(), 1, 1, NULL);
	//Kopiramo bajtove iz DImage u Bitmapu(RGB) sa kojom radimo
	CBitmap image;                       //broj color ravni?? br bitova po pixelu 
	image.CreateBitmap(img->Width(), img->Height(), 4, 8, NULL);
	//1=crno-bela, 8=RGB   ptr na bitove img-a
	image.SetBitmapBits(img->Width() * img->Height() * img->BPP(), img->GetDIBBits()); // kopiramo sve bajtove iz DImage u Bitmapu

	CDC* srcDC = new CDC();  //RGB slika  / prava slika
	CDC* dstDC = new CDC();  //monohromtsko avioncee od prez, maska
	srcDC->CreateCompatibleDC(pDC);
	dstDC->CreateCompatibleDC(pDC);

	CBitmap* srcOldBitmap = srcDC->SelectObject(&image);
	CBitmap* dstOldBitmap = dstDC->SelectObject(&mask);

	//Pravimo masku 
	//30:10 https://www.youtube.com/watch?v=hUm_KS8FG4I&list=PLWLPHZCdUNsOh4telXXzBG_KMSikT_MTm&index=11&ab_channel=RII1999
	//Bukv sve isto ko sa prezentacija
	COLORREF removeColor = srcDC->GetPixel(0, 0); //1. pixel == pozadinska boja
	COLORREF srcOldBckColor = srcDC->SetBkColor(removeColor); //1. pixel setujemo kao ceo background! 

	//RGB slika u Monohromatsku. Automatski se kod nje bg color pretvara u belu boju, ostalo u crnu
	dstDC->BitBlt(0, 0, img->Width(), img->Height(), srcDC, 0, 0, SRCCOPY);//sada je dstDC crno avionce sa belom pozadinom. 26 slajdm bela pozadina crni avion (mona liza)
	//kopiramo img sa srcDC na dstDC 

	//Menjamo boje i za bk i text i odstranjujemo pozadinsku boju kod RGB slike
	COLORREF srcOldTextColor = srcDC->SetTextColor(RGB(255, 255, 255)); //RGB slika: avionce je belo
	srcDC->SetBkColor(RGB(0, 0, 0)); //RGB slika: bg je crn
	//Monohromatska u RGB sliku! bg crna && bg bela => bg crna       avionce bela && avionce crna(ali msm da nije skroz crn, vec da su nekako sacuvane boje...)  =>  avionce RGB 
	srcDC->BitBlt(0, 0, img->Width(), img->Height(), dstDC, 0, 0, SRCAND); //sada je avionce RGB, a pozadina crna.  27 slajd

	dstDC->SelectObject(dstOldBitmap);
	delete dstDC; //oslobadjamo resurse, 28 sladj


	srcDC->SelectObject(&mask);
	//pDC=memDC jer smo tako prosledili u fji
	pDC->BitBlt(x, y, img->Width(), img->Height(), srcDC, 0, 0, SRCAND); //Iscrtavamo masku na pDC.-bela boja(pozadina) && monohromatska slika(maska==(crno avionce sa bg belom)) => crno avionce, beli bg

	srcDC->SelectObject(&image);                                //OR
	pDC->BitBlt(x, y, img->Width(), img->Height(), srcDC, 0, 0, SRCPAINT); //RGB slika i transparentna pozadina(u nasem slucaju bela)
	srcDC->SelectObject(srcOldBitmap);
	delete srcDC;
}

void CMonaLizaView::SetPuzzle(CDC* pDC, CBitmap* bmp)
{
	pDC->SelectObject(bmp);
	DrawGrid(pDC);
	//====================
	int oldGMode = pDC->SetGraphicsMode(GM_ADVANCED);
	XFORM oldForm;
	pDC->GetWorldTransform(&oldForm);

	//Ukoliko hoces sa true(da citas transformacije odozgo na dole) samo obrni redosled komandi,
	//ali lakse je sa false(da citas transoformacije odzdo na gore) jer prvo mozes vidis sliku pa da transformises, a ne prvo da radis transformacije pa onda da nagadjas gde ce slika da bude <3

	//0,0

	//ovo 22 je samo stelovanje
	Translate(pDC, 128 - 33, 128 - 35, false); //transliramo ceo koordinatni sistem, ali biramo koordinate kao da koord. sistem uopste nije bio rotiran ili mirrorovan... x raste na desno i y na levo
	Mirror(pDC, true, false, false); //obrnemo ceo koordinatni sistem po x osi "in-place"
	Rotate(pDC, 15, false); //rotiramo ceo sistem
	Translate(pDC, -(128), -(128), false); //drugo, transliramo ceo sistem, a posto je slika 256x256, mi premestili sliku u centar

	DrawTransparent(pDC, &part[0][1], 0, 0); //prvo se ovo crta (jer smo svuda stavili false)  //OK /2 0
	pDC->SetWorldTransform(&oldForm);

	//0,1


	Translate(pDC, 150, 0, false); //6.
	Translate(pDC, 128 - 36, 125 - 24, false); //5.
	Rotate(pDC, -79, false); //4.
	Mirror(pDC, true, false, false); //3.
	Translate(pDC, -(128), -(128), false); //2.

	DrawTransparent(pDC, &part[1][0], 0, 0); //1.   //OK
	pDC->SetWorldTransform(&oldForm);

	//0,2 0,0

	Translate(pDC, 2 * 150, 0, false);
	Translate(pDC, 128 - 33, 128 - 34, false);
	Rotate(pDC, -23, false);
	Mirror(pDC, true, false, false);
	Translate(pDC, -(128), -(128), false);

	DrawTransparent(pDC, &part[2][1], 0, 0);  
	pDC->SetWorldTransform(&oldForm);

	//1,0  0 1   2 1

	Translate(pDC, 0, 150, false);
	Translate(pDC, 128 - 22, 128 - 18, false);
	Rotate(pDC, 95, false);
	Mirror(pDC, true, false, false);
	Translate(pDC, -(116), -(128), false);

	DrawTransparent(pDC, &part[0][2], 0, 0);// 2 1
	pDC->SetWorldTransform(&oldForm);

	//1,0  0 1   2 1   0 2

	Translate(pDC, 150, 150, false);
	Translate(pDC, 128 - 30, 128 - 37, false);
	Rotate(pDC, 26, false);
	Mirror(pDC, true, false, false);
	Translate(pDC, -(128), -(128), false);

	DrawTransparent(pDC, &part[1][1], 0, 0);
	pDC->SetWorldTransform(&oldForm);

	//1,0  0 1   2 1   0 2    1 1

	Translate(pDC, 2 * 150, 150, false);
	Translate(pDC, 128 - 22, 128 - 22, false);
	Rotate(pDC, 156, false);
	Mirror(pDC, true, false, false);
	Translate(pDC, -(128), -(128), false);

	DrawTransparent(pDC, &part[1][2], 0, 0); //OK
	pDC->SetWorldTransform(&oldForm);

	//1,0  0 1   2 1   0 2    1 1    1 2

	Translate(pDC, 0, 2 * 150, false);
	Translate(pDC, 128 - 35, 128 - 35, false);
	Rotate(pDC, -20, false);
	Mirror(pDC, true, false, false);
	Translate(pDC, -(128), -(128), false);

	DrawTransparent(pDC, &part[2][2], 0, 0); //OK
	pDC->SetWorldTransform(&oldForm);

	//2,1  1,0

	Translate(pDC, 150, 2 * 150, false);
	Translate(pDC, 128 - 32, 128 - 37, false);
	Rotate(pDC, 3, false);
	Mirror(pDC, true, false, false);
	Translate(pDC, -(128), -(128), false);

	DrawTransparent(pDC, &part[0][0], 0, 0);  //OK
	pDC->SetWorldTransform(&oldForm);

	//2,2

	Translate(pDC, 2 * 150, 2 * 150, false);
	Translate(pDC, 128 - 33, 128 - 20, false);
	Rotate(pDC, -118, false);
	Mirror(pDC, true, false, false);
	Translate(pDC, -(128), -(128), false);

	DrawTransparent(pDC, &part[2][0], 0, 0); //OK
	pDC->SetWorldTransform(&oldForm);

	pDC->SetGraphicsMode(oldGMode);
}



// CMonaLizaView diagnostics

#ifdef _DEBUG
void CMonaLizaView::AssertValid() const
{
	CView::AssertValid();
}

void CMonaLizaView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CMonaLizaDoc* CMonaLizaView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CMonaLizaDoc)));
	return (CMonaLizaDoc*)m_pDocument;
}
#endif //_DEBUG


// CMonaLizaView message handlers


void CMonaLizaView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default

	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}
