#include <vcl.h>
#pragma hdrstop
#include "WP_1.h"
#include <System.SysUtils.hpp>
#include <System.Types.hpp>
#include <memory>

#pragma package(smart_init)
#pragma resource "*.dfm"

TFrmExchange *FrmExchange;

struct TStdRate { double buy; double sell; };

static bool GetStdRate(const UnicodeString& cur, TStdRate &r)
{
    if (cur == L"USD") { r.buy = 39.50; r.sell = 40.20; return true; }
    if (cur == L"EUR") { r.buy = 42.80; r.sell = 43.60; return true; }
    if (cur == L"PLN") { r.buy =  9.20; r.sell =  9.60; return true; }
    return false;
}

static bool TryParseD(const UnicodeString& s, double &v)
{
    try {
        UnicodeString t = s.Trim();
        t = StringReplace(t, L",", L".", TReplaceFlags() << rfReplaceAll);
        TFormatSettings fs; fs.DecimalSeparator = '.';
        v = StrToFloat(t, fs);
        return true;
    } catch (...) { return false; }
}

static UnicodeString Fmt2(double x)
{
    TFormatSettings fs; fs.DecimalSeparator = ','; fs.ThousandSeparator = ' ';
    return FormatFloat(L"0.00", x, fs);
}

static UnicodeString Fmt4(double x)
{
    TFormatSettings fs; fs.DecimalSeparator = ','; fs.ThousandSeparator = ' ';
    return FormatFloat(L"0.0000", x, fs);
}

__fastcall TFrmExchange::TFrmExchange(TComponent* Owner)
    : TForm(Owner)
{
}

void __fastcall TFrmExchange::BuildStdPanel()
{
    if (GbStd) return;

    GbStd = new TGroupBox(this);
    GbStd->Parent  = this;
    GbStd->Caption = L"Стандартний курс";
    GbStd->Align   = alNone;
    GbStd->Width   = 240;
    GbStd->Height  = 105;
    GbStd->Anchors = TAnchors() << akTop;

    int left = LbCurrency ? LbCurrency->Left : 12;
    int top  = LbCurrency ? (LbCurrency->Top + LbCurrency->Height + 6) : 12;
    GbStd->Left = left;
    GbStd->Top  = top;

    LbStdTitle = new TLabel(GbStd);
    LbStdTitle->Parent = GbStd;
    LbStdTitle->Left = 12;
    LbStdTitle->Top  = 24;

    LbStdBuy = new TLabel(GbStd);
    LbStdBuy->Parent = GbStd;
    LbStdBuy->Left = 12;
    LbStdBuy->Top  = 52;

    LbStdSell = new TLabel(GbStd);
    LbStdSell->Parent = GbStd;
    LbStdSell->Left = 12;
    LbStdSell->Top  = 72;
}

void __fastcall TFrmExchange::UpdateStdPanel()
{
    if (!GbStd) BuildStdPanel();

    UnicodeString cur = CbCurrency ? CbCurrency->Text : L"";
    TStdRate r;
    if (GetStdRate(cur, r))
    {
        LbStdTitle->Caption = L"Валюта: " + cur;
        LbStdBuy->Caption   = L"Курс купівлі:  " + Fmt4(r.buy);
        LbStdSell->Caption  = L"Курс продажу: " + Fmt4(r.sell);
    }
    else
    {
        LbStdTitle->Caption = L"Валюта: -";
        LbStdBuy->Caption   = L"Курс купівлі:  -";
        LbStdSell->Caption  = L"Курс продажу: -";
    }
}

static void ShowStdDialogNear(TForm* owner, TControl* anchor,
                              const UnicodeString& cur, const TStdRate& r)
{
    std::unique_ptr<TForm> dlg(new TForm(owner));
    dlg->BorderStyle  = bsDialog;
    dlg->BorderIcons  = TBorderIcons();
    dlg->Caption      = L"Стандартний курс";
    dlg->ClientWidth  = 240;
    dlg->ClientHeight = 110;
    dlg->Position     = poDesigned;

    TPoint scr = anchor
        ? anchor->ClientToScreen(Point(0, anchor->Height))
        : Point(owner->Left, owner->Top);

    dlg->Left = scr.x;
    dlg->Top  = scr.y + 6;

    TLabel *t = new TLabel(dlg.get());
    t->Parent = dlg.get();
    t->Left = 12; t->Top = 12;
    t->Caption = L"Валюта: " + cur;

    TLabel *b = new TLabel(dlg.get());
    b->Parent = dlg.get();
    b->Left = 12; b->Top = 40;
    b->Caption = L"Курс купівлі:  " + Fmt4(r.buy);

    TLabel *s = new TLabel(dlg.get());
    s->Parent = dlg.get();
    s->Left = 12; s->Top = 60;
    s->Caption = L"Курс продажу: " + Fmt4(r.sell);

    TButton *ok = new TButton(dlg.get());
    ok->Parent = dlg.get();
    ok->Left = dlg->ClientWidth - 88;
    ok->Top  = dlg->ClientHeight - 34;
    ok->Width = 75; ok->Height = 25;
    ok->Caption = L"OK";
    ok->ModalResult = mrOk;

    dlg->ShowModal();
}

void __fastcall TFrmExchange::ShowStdDialogAndMaybeFill()
{
    if (FInitializing) return;

    UnicodeString cur = CbCurrency ? CbCurrency->Text : L"";
    TStdRate r;
    if (!GetStdRate(cur, r)) return;

    TControl* anchor = LbCurrency
        ? static_cast<TControl*>(LbCurrency)
        : static_cast<TControl*>(CbCurrency);

    ShowStdDialogNear(this, anchor, cur, r);
    UpdateStdPanel();
}

void __fastcall TFrmExchange::UpdateUI()
{
    bool buyOp = (RgDirection && RgDirection->ItemIndex == 0);

    if (LbAmount)
        LbAmount->Caption = buyOp
            ? L"Сума (грн):"
            : L"Сума (" + CbCurrency->Text + L"):";

    if (EdBuyRate)  EdBuyRate->Color  = clWindow;
    if (EdSellRate) EdSellRate->Color = clWindow;

    if (buyOp)
    {
        if (EdSellRate) EdSellRate->Color = clInfoBk;
        if (LbSellRate) LbSellRate->Font->Color = clHighlight;
        if (LbBuyRate)  LbBuyRate->Font->Color  = clWindowText;
    }
    else
    {
        if (EdBuyRate)  EdBuyRate->Color = clInfoBk;
        if (LbBuyRate)  LbBuyRate->Font->Color  = clHighlight;
        if (LbSellRate) LbSellRate->Font->Color = clWindowText;
    }

    UpdateStdPanel();
}

void __fastcall TFrmExchange::FormCreate(TObject *Sender)
{
    try
    {
        FInitializing = true;

        if (RgDirection) RgDirection->ItemIndex = 0;

        if (CbCurrency && CbCurrency->Items->Count == 0)
        {
            CbCurrency->Items->Add(L"USD");
            CbCurrency->Items->Add(L"EUR");
            CbCurrency->Items->Add(L"PLN");
            CbCurrency->ItemIndex = 0;
        }

        if (EdBuyRate)  EdBuyRate->TextHint  = L"Напр., 39.50";
        if (EdSellRate) EdSellRate->TextHint = L"Напр., 40.20";
        if (EdAmount)   EdAmount->TextHint   = L"Сума у грн/валюті";
        if (LblResult)  LblResult->Caption   = L"Результат: —";

        if (LbBuyRate)  LbBuyRate->AutoSize  = false;
        if (LbSellRate) LbSellRate->AutoSize = false;

        BuildStdPanel();
        UpdateUI();

        if (EdBuyRate)  EdBuyRate->OnKeyPress  = EdNumericKeyPress;
        if (EdSellRate) EdSellRate->OnKeyPress = EdNumericKeyPress;
        if (EdAmount)   EdAmount->OnKeyPress   = EdNumericKeyPress;

        FInitializing = false;
    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
        FInitializing = false;
    }
}

void __fastcall TFrmExchange::RgDirectionClick(TObject *Sender)
{
    try { UpdateUI(); }
    catch (Exception &e) { ShowMessage(e.Message); }
}

void __fastcall TFrmExchange::CbCurrencyChange(TObject *Sender)
{
    try
    {
        UpdateUI();
        ShowStdDialogAndMaybeFill();
    }
    catch (Exception &e) { ShowMessage(e.Message); }
}

void __fastcall TFrmExchange::BtnCalcClick(TObject *Sender)
{
    try
    {
        UnicodeString cur = CbCurrency->Text;
        TStdRate std;
        bool haveStd = GetStdRate(cur, std);

        double buy, sell, amount;
        bool okBuy  = TryParseD(EdBuyRate->Text,  buy)  && buy  > 0;
        bool okSell = TryParseD(EdSellRate->Text, sell) && sell > 0;
        bool okAmt  = TryParseD(EdAmount->Text,   amount) && amount > 0;

        if (!okAmt) throw Exception(L"Некоректна сума.");

        bool buyOp = (RgDirection && RgDirection->ItemIndex == 0);

        if (buyOp)
        {
            if (!okSell)
            {
                if (!haveStd) throw Exception(L"Немає стандартного курсу продажу.");
                sell = std.sell;
            }
            double got = amount / sell;
            LblResult->Caption =
                L"Результат: " + Fmt2(got) + L" " + cur +
                L" (курс продажу " + Fmt4(sell) + L")";
        }
        else
        {
            if (!okBuy)
            {
                if (!haveStd) throw Exception(L"Немає стандартного курсу купівлі.");
                buy = std.buy;
            }
            double got = amount * buy;
            LblResult->Caption =
                L"Результат: " + Fmt2(got) + L" грн" +
                L" (курс купівлі " + Fmt4(buy) + L")";
        }
    }
    catch (Exception &e) { ShowMessage(e.Message); }
}

void __fastcall TFrmExchange::BtnCloseClick(TObject *Sender)
{
    try { Close(); }
    catch (Exception &e) { ShowMessage(e.Message); }
}

void __fastcall TFrmExchange::EdNumericKeyPress(TObject *Sender, System::WideChar &Key)
{
    try
    {
        if ((Key >= '0' && Key <= '9') || Key == 8) return;
        if (Key == ',' || Key == '.') { Key = ','; return; }
        Key = 0;
    }
    catch (...) { }
}

