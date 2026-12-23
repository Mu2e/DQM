
#include "DQM/inc/DqmMetrics.hh"
#include "TH1D.h"
#include "TF1.h"
#include <iomanip>
#include <iostream>

int mu2e::DqmMetrics::stm(TDirectory& dir){
  TH1D* hh;
  // Update version history 
  hh = (TH1D*)dir.Get("Ver");
  addMean(hh,"stm", "gen", "version",20,0);

  // To extract TF1 stored parameters we use addVar()
  // HPGe Crystall Ball Fit
  hh = (TH1D*)dir.Get("RawADCHPGe"); // name when opening root file
  if (hh) {
    if (auto* fit = hh->GetFunction("hpgeRawBaseline")) {
      const double mu = fit->GetParameter(1);
      const double muErr = fit->GetParError(1);

      const double sigm = fit->GetParameter(2);
      const double sigmErr = fit->GetParError(2);

      // Do we want to store the goodness of fit?

      addVar("stm", "calib", "hpgeRawMean", mu, muErr, cOK, 2);
      addVar("stm", "calib", "hpgeRawSigma", sigm, sigmErr, cOK, 2);
    
    } // Make sure we can extract a fit
  } else {
    addVar("stm", "calib", "hpgeRawMean", 0.0, 0.0, cmiss, 2);
    addVar("stm", "calib", "hpgeRawSigma", 0.0, 0.0, cmiss, 2);
  }

  // LaBr Gaussian Fit
  hh = (TH1D*)dir.Get("RawADCLaBr"); // name when opening root file
  if (hh) {
    if (auto* fit = hh->GetFunction("labrBaseLineCore")) {
      const double mu = fit->GetParameter(1);
      const double muErr = fit->GetParError(1);

      const double sigm = fit->GetParameter(2);
      const double sigmErr = fit->GetParError(2);

      // Do we want to store the goodness of fit?

      addVar("stm","calib","labrRawMean",mu, muErr,cOK,2);
      addVar("stm","calib","labrRawSigma",sigm, sigmErr,cOK,2);
    } // Make sure we can extract a fit
  } else {
    addVar("stm", "calib", "labrRawMean", 0.0, 0.0, cmiss, 2);
    addVar("stm", "calib", "labrRawSigma", 0.0, 0.0, cmiss, 2);
  }

  // 662 KeV Fit for HPGe
  hh = (TH1D*)dir.Get("PHSpectrumHPGe662");
  if (hh) {
    if (auto* fit = hh->GetFunction("hpge662Gaussian")) {
      const double mu = fit->GetParameter(1);
      const double muErr = fit->GetParError(1);

      const double sigm = fit->GetParameter(2);
      const double sigmErr = fit->GetParError(2);
      const double chi2 = fit->GetChisquare();
      const int NDF = fit->GetNDF();

      // Extract
      if (NDF > 0) {
        const double fitParam = chi2 / NDF;
        addVar("stm", "calib","hpge662Chi2NDF", fitParam,0.0,cOK,2);
      }

      addVar("stm","calib","hpge662Mean",mu, muErr,cOK,2);
      addVar("stm","calib","hpge662Sigma",sigm, sigmErr,cOK,2);
    }
  } else {
    addVar("stm","calib","hpge662Mean", 0.0, 0.0, cmiss, 2);
    addVar("stm","calib","hpge662Sigma", 0.0, 0.0, cmiss, 2);
    addVar("stm","calib","hpge662Chi2NDF", 0.0, 0.0, cmiss, 2);
  }

  // 344 KeV Fit for LaBr
  hh = (TH1D*)dir.Get("PHSpectrumLaBr344");
  if (hh) {
    if (auto* fit = hh->GetFunction("labr344Peak")) {
      const double mu = fit->GetParameter(1);
      const double muErr = fit->GetParError(1);

      const double sigm = fit->GetParameter(2);
      const double sigmErr = fit->GetParError(2);
      const double chi2 = fit->GetChisquare();
      const int NDF = fit->GetNDF();

      // Extract
      if (NDF > 0) {
        const double fitParam = chi2 / NDF;
        addVar("stm", "calib","labr344Chi2NDF", fitParam,0.0,cOK,2);
      }

      addVar("stm","calib","labr344Mean",mu, muErr,cOK,2);
      addVar("stm","calib","labr344Sigma",sigm, sigmErr,cOK,2);

      // TODO : Get Estimated background counts
    }
  } else {
    addVar("stm","calib","labr344Mean", 0.0, 0.0, cmiss, 2);
    addVar("stm","calib","labr344Sigma", 0.0, 0.0, cmiss, 2);
    addVar("stm","calib","labr344Chi2NDF", 0.0, 0.0, cmiss, 2);
  }


  // LaBr Doublet Fit 
  hh = (TH1D*)dir.Get("PHSpectrumLaBr138");
  if (hh) {
    if (auto* fit = hh->GetFunction("labr138doublet")) {
      // There are two mus and sigmas here due to double gaussian fit
      const double mu1 = fit->GetParameter(1);
      const double muErr1 = fit->GetParError(1);
      const double sigm1 = fit->GetParameter(2);
      const double sigmErr1 = fit->GetParError(2);

      const double mu2 = fit->GetParameter(4);
      const double muErr2 = fit->GetParError(4);
      const double sigm2 = fit->GetParameter(5);
      const double sigmErr2 = fit->GetParError(5);      

      const double chi2 = fit->GetChisquare();
      const int NDF = fit->GetNDF();

      // Extract
      if (NDF > 0) {
        const double fitParam = chi2 / NDF;
        addVar("stm", "calib","labrDoubletChi2NDF", fitParam,0.0,cOK,2);
      }
      // Peak 1 at ~ 1436 KeV
      addVar("stm","calib","labrDoubletMean1",mu1, muErr1,cOK,2);
      addVar("stm","calib","labrDoubletSigma1",sigm1, sigmErr1,cOK,2);

      // Peak 2 at ~ 1468 KeV
      addVar("stm","calib","labrDoubletMean2",mu2, muErr2,cOK,2);
      addVar("stm","calib","labrDoubletSigma2",sigm2, sigmErr2,cOK,2);
    }
  } else {
    // cmiss is used when histogram does not exist 
    addVar("stm", "calib", "labrDoubletMean1", 0.0, 0.0, cmiss, 2);
    addVar("stm", "calib", "labrDoubletSigma1", 0.0, 0.0, cmiss, 2);
    addVar("stm", "calib", "labrDoubletMean2", 0.0, 0.0, cmiss, 2);
    addVar("stm", "calib", "labrDoubletSigma2", 0.0, 0.0, cmiss, 2);
    addVar("stm", "calib", "labrDoubletChi2NDF", 0.0, 0.0, cmiss, 2);
  }
  
  return 0;
}
