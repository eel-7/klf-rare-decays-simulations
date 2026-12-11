//=================================================//
// utils
// Author: Elija Engelhardt
// Date: 25/11/2026
//=================================================//

#include <iostream>

#include "util.hpp"
#include "Math/Vector4Dfwd.h"
#include "TDirectory.h"
#include "TH1.h"
#include "TH1D.h"
#include <cmath>
#include <cstdlib>

#define DEBUG

ROOT::Math::PxPyPzMVector get4Momentum( std::vector<double> momentum, double mass ) {

    if ( momentum.size() != 3 ) {
        std::cerr << "[ERROR] Size of particle momentum is not 3" << std::endl;
        exit(1);
    }

    double p2 = momentum.at(0)*momentum.at(0) + momentum.at(1)*momentum.at(1) + momentum.at(2)*momentum.at(2);
    double E = std::sqrt(p2 + mass*mass);

    // ROOT::Math::PxPyPzEVector fourMomentum(momentum.at(0), momentum.at(1), momentum.at(2), E);
    ROOT::Math::PxPyPzMVector fourMomentum(momentum.at(0), momentum.at(1), momentum.at(2), mass);

#ifdef DEBUG
    std::cout << "[DEBUG] x momentum      = " << momentum.at(0) << std::endl;
    std::cout << "[DEBUG] y momentum      = " << momentum.at(1) << std::endl;
    std::cout << "[DEBUG] z momentum      = " << momentum.at(2) << std::endl;
    std::cout << "[DEBUG] mass            = " << mass << std::endl;
    std::cout << "[DEBUG] energy          = " << E << std::endl;
    std::cout << "[DEBUG] fourMomentum Px = " << fourMomentum.Px() << std::endl;
    std::cout << "[DEBUG] fourMomentum Py = " << fourMomentum.Py() << std::endl;
    std::cout << "[DEBUG] fourMomentum Pz = " << fourMomentum.Pz() << std::endl;
    std::cout << "[DEBUG] fourMomentum E  = " << fourMomentum.E() << std::endl;
    std::cout << "[DEBUG] fourMomentum mass  = " << fourMomentum.M() << std::endl;
#endif

    return fourMomentum;
}

ROOT::Math::PxPyPzMVector get4Momentum(ROOT::Math::XYZVector momentum, double mass) {

    ROOT::Math::PxPyPzMVector fourMomentum(momentum.X(), momentum.Y(), momentum.Z(), mass);

#ifdef DEBUG
    std::cout << "[DEBUG] x momentum      = " << momentum.X() << std::endl;
    std::cout << "[DEBUG] y momentum      = " << momentum.Y() << std::endl;
    std::cout << "[DEBUG] z momentum      = " << momentum.Y() << std::endl;
    std::cout << "[DEBUG] mass            = " << mass << std::endl;
    // std::cout << "[DEBUG] energy          = " << E << std::endl;
    std::cout << "[DEBUG] fourMomentum Px = " << fourMomentum.Px() << std::endl;
    std::cout << "[DEBUG] fourMomentum Py = " << fourMomentum.Py() << std::endl;
    std::cout << "[DEBUG] fourMomentum Pz = " << fourMomentum.Pz() << std::endl;
    std::cout << "[DEBUG] fourMomentum E  = " << fourMomentum.E() << std::endl;
    std::cout << "[DEBUG] fourMomentum mass  = " << fourMomentum.M() << std::endl;
#endif

    return fourMomentum;
}


// Class Particle

ROOT::Math::PxPyPzMVector Particle::fourMomentum() {

    ROOT::Math::PxPyPzMVector fourMom( Particle::threeMomentum.X(), Particle::threeMomentum.Y(), Particle::threeMomentum.Z(), Particle::mass );

#ifdef DEBUG
    std::cout << "[DEBUG] x momentum      = " << Particle::threeMomentum.X() << std::endl;
    std::cout << "[DEBUG] y momentum      = " << Particle::threeMomentum.Y() << std::endl;
    std::cout << "[DEBUG] z momentum      = " << Particle::threeMomentum.Y() << std::endl;
    std::cout << "[DEBUG] mass            = " << Particle::mass << std::endl;
    // std::cout << "[DEBUG] energy          = " << E << std::endl;
    std::cout << "[DEBUG] fourMomentum Px = " << fourMom.Px() << std::endl;
    std::cout << "[DEBUG] fourMomentum Py = " << fourMom.Py() << std::endl;
    std::cout << "[DEBUG] fourMomentum Pz = " << fourMom.Pz() << std::endl;
    std::cout << "[DEBUG] fourMomentum E  = " << fourMom.E() << std::endl;
    std::cout << "[DEBUG] fourMomentum mass  = " << fourMom.M() << std::endl;
#endif

    return fourMom;
}

TGraphErrors* extractResolution(TH2D* twoDHisto) {
#ifdef DEBUG
    std::cout << "[DEBUG] In routine extractResolution" << std::endl;
#endif
    // int num_bins  = twoDHisto->GetNbinsX();
    int num_bins  = twoDHisto->GetXaxis()->GetNbins();
#ifdef DEBUG
    std::cout << "[DEBUG] num_bins = " << num_bins << std::endl;
#endif
    double xBinWidth = twoDHisto->GetXaxis()->GetBinWidth(1);
#ifdef DEBUG
    std::cout << "[DEBUG] xBinWidth = " << xBinWidth << std::endl;
#endif
    double xMin = twoDHisto->GetXaxis()->GetBinCenter(1) - xBinWidth*0.5;
#ifdef DEBUG
    std::cout << "[DEBUG] xMin = " << xMin << std::endl;
#endif
    double xMax = twoDHisto->GetXaxis()->GetBinCenter(num_bins) + xBinWidth*0.5;
#ifdef DEBUG
    std::cout << "[DEBUG] xMax = " << xMax << std::endl;
#endif
    std::vector<double> x_vals;
    std::vector<double> xerr_vals;
    std::vector<double> y_vals;
    std::vector<double> yerr_vals;
    // TH1D* tmp;
    double rmsReso = 0.0;
    double rmsErr = 0.0;
#ifdef DEBUG
    std::cout << "[DEBUG] Before loop" << std::endl;
#endif
    for(int bin = 1; bin < num_bins+1; bin++){
        rmsReso = 0.0;
        TH1D* tmp = (TH1D*)twoDHisto->ProjectionY("tmp_proj", bin, bin+1);
        //TF1 * func = new TF1("fitFunc", "gaus", -1.0, 1.0);
        //tmp->Fit(func);
        //rmsReso = func->GetParameter(2);
        //rmsErr  = func->GetParError(2);
        // if(rmsErr > rmsReso){
        rmsReso = tmp->GetRMS();
        rmsErr  = tmp->GetRMSError();
        //}
        x_vals.push_back(twoDHisto->GetXaxis()->GetBinCenter(bin));
        xerr_vals.push_back(xBinWidth*0.5);
        y_vals.push_back(rmsReso);
        yerr_vals.push_back(rmsErr);
        //delete func;
        gDirectory->Delete("tmp_proj");
    }
#ifdef DEBUG
    std::cout << "[DEBUG] After loop" << std::endl;
#endif
    TGraphErrors* finalResoGraph = new TGraphErrors(num_bins, x_vals.data(), y_vals.data(), xerr_vals.data(), yerr_vals.data());
    return finalResoGraph;
}
