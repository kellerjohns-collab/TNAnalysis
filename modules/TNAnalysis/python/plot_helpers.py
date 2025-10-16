import ROOT
ROOT.PyConfig.DisableRootLogon = True
ROOT.PyConfig.IgnoreCommandLineOptions = True
ROOT.gROOT.SetBatch(True)
ROOT.gErrorIgnoreLevel = ROOT.kWarning

from ROOT import TColor, TLine
from TNAnalysis.loader import lib as plot


def hist_integral(hist):
    b = hist[0]
    if type(b) is list:
        return b[0]
    else:
        return b


def hist_error(hist):
    b = hist[0]
    if type(b) is list:
        return (b[1], b[2])


def style_sample(hist, sample):
    hist.SetTitle(sample.label)
    if sample.fill:
        hist.SetFillColor(sample.fill)
        hist.SetLineColor(TColor.GetColorDark(sample.line)
                          if sample.fill == sample.line else sample.line)
    else:
        hist.SetLineColor(sample.line)


def vertical_separator(pad, x, dashed=False, ymin=-1, ymax=-1):
    pad.cd()
    if ymin != -1 and ymax != -1:
        line = TLine(x, ymin, x, ymax)
    elif pad.GetLogy():
        line = TLine(x, 10**pad.GetUymin(), x, 10**pad.GetUymax())
    else:
        line = TLine(x, pad.GetUymin(), x, pad.GetUymax())
    line.SetLineColor(922)
    if dashed:
        line.SetLineStyle(2)
    line.Draw()
    return line


__all__ = ['plot', 'hist_error', 'hist_integral',
           'style_sample', 'vertical_separator']
