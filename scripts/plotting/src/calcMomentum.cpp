//============================================//
// Functions for calculating the momentum     //
// Author: Elija Engelhardt
// Date: 25/11/2026
//============================================//

#include "calcMomentum.hpp"
#include "Math/Vector3Dfwd.h"
#include "RtypesCore.h"

#include <cmath>
#include <iostream>



double momentum( std::vector<double> mom1, std::vector<double> mom2 ) {
    // calculates the momentum of kaon from the momenta of the two pions

    double mom;

    return mom;
}

double openingAngle(ROOT::Math::XYZVector vec1, ROOT::Math::XYZVector vec2) {

    // Eventually this should go into the parsing program so that there can be a branch in a TTree which is the opening angle

    double mag1 = std::sqrt(vec1.Mag2());
    double mag2 = std::sqrt(vec2.Mag2());

    double dot = vec1.Dot(vec2);

    double cosDelta = dot / (mag1*mag2);
    double delta = std::acos(cosDelta);

    return delta;
}

double cosOpeningAngle(ROOT::Math::XYZVector vec1, ROOT::Math::XYZVector vec2) {

    // Eventually this should go into the parsing program so that there can be a branch in a TTree which is the opening angle

    double mag1 = std::sqrt(vec1.Mag2());
    double mag2 = std::sqrt(vec2.Mag2());

    double dot = vec1.Dot(vec2);

    double cosDelta = dot / (mag1*mag2);

    return cosDelta;
}



std::vector<TH2D*> openingAnglePlot( TChain* ch1, TChain* ch2 ) {

    std::vector<TH2D*> hists;

    // ch1 is Ntuple1
    // ch2 is Ntuple2

    // variables I will need
    // Ntuple1
    double evtNb1       = 0;
    double kaonDK_momX  = 0;
    double kaonDK_momY  = 0;
    double kaonDK_momZ  = 0;
    // Ntuple2
    double evtNb2       = 0;
    double pdg          = 0;
    double dkPrtclMomX  = 0;
    double dkPrtclMomY  = 0;
    double dkPrtclMomZ  = 0;
    double trackID      = 0;
    double parentID     = 0;

    // setting branch addresses
    ch1->SetBranchAddress("evtNb", &evtNb1);
    ch1->SetBranchAddress("kaonDK_momX", &kaonDK_momX);
    ch1->SetBranchAddress("kaonDK_momY", &kaonDK_momY);
    ch1->SetBranchAddress("kaonDK_momZ", &kaonDK_momZ);

    ch2->SetBranchAddress("evtNb", &evtNb2);
    ch2->SetBranchAddress("DKparticle_PDGEncoding", &pdg);
    ch2->SetBranchAddress("DKparticle_momX", &dkPrtclMomX);
    ch2->SetBranchAddress("DKparticle_momY", &dkPrtclMomY);
    ch2->SetBranchAddress("DKparticle_momZ", &dkPrtclMomZ);
    ch2->SetBranchAddress("DKparticle_trackID", &trackID);
    ch2->SetBranchAddress("DKparticle_parentID", &parentID);

    // declare histograms
    // momentum vs opening angle
    TH2D *hist_openingAngle = new TH2D("h_openingAngleMomentum", ";Opening angle, #delta, [rad];Momentum [GeV/c];Counts", 100, 0, M_PI, 100, 0, 10);
    TH2D *hist_cosOpeningAngle = new TH2D("h_cosOpeningAngleMomentum", ";Opening angle, #cos#delta;Momentum [GeV/c];Counts", 100, -1, 1, 100, 0, 10);

    Long64_t nEvents = ch1->GetEntries();
    Long64_t nEvents2 = ch2->GetEntries();

    Long64_t n = 0;

    for (Long64_t i=0; i<nEvents; ++i) {

        ch1->GetEntry(i);
        std::vector<ROOT::Math::XYZVector> momenta;
        int nDKparticles = 0;

        for (Long64_t j=n; j<nEvents2; ++j) {

            ch2->GetEntry(j);

            if (evtNb2 < evtNb1) continue;

            if (evtNb2 == evtNb1) {
                // check for pi+ or pi-
                if (pdg == 211 || pdg == -211) {
                    nDKparticles += 1;
                    ROOT::Math::XYZVector p_temp(dkPrtclMomX, dkPrtclMomY, dkPrtclMomZ);
                    momenta.push_back(p_temp);
                    // momenta.at(nDKparticles-1).SetXYZ(dkPrtclMomX, dkPrtclMomY, dkPrtclMomZ);
                }
                else {
                    std::cout << "Decay particle is not a pi+ or pi-. Skipping..." << std::endl;
                }
            }

            if (evtNb2 > evtNb1) {
                // set the loop to start here next time
                n=j;
                break;
            }
        }

        if (momenta.size() == 2) {
            double delta = openingAngle(momenta.at(0), momenta.at(1));
            double p = std::sqrt(kaonDK_momX*kaonDK_momX + kaonDK_momY*kaonDK_momY + kaonDK_momZ*kaonDK_momZ);
            double cosDelta = cosOpeningAngle(momenta.at(0), momenta.at(1));

            hist_openingAngle->Fill(delta, p);
            hist_cosOpeningAngle->Fill(cosDelta, p);
        }
        else {
            std::cout << "There are not 2 decay particles that are pi+ pi-. Not adding to histogram..." << std::endl;
        }
        momenta.clear();
    }

    hists.push_back(hist_openingAngle);
    hists.push_back(hist_cosOpeningAngle);

    return hists;
}


double fitfunction( double *x, double *par ) {
    double result = par[0]/(std::sqrt(x[0]) + par[1]*x[0]) + par[2];
    return result;
}


double fitfunction2( double *x, double *par ) {
    double term1 = par[0]*x[0]/(par[1]*x[0]*x[0]+par[2]);
    double term2 = par[3]*x[0]/(par[4]*x[0]*x[0]+par[5]);
    double term3 = par[6]/(par[7]*x[0]*x[0]+par[8]);
    double pk = term1 + std::sqrt(term2*term2 + term3);

    return pk;
}

double fitfunction3( double *x, double *par ) {
    double costheta = std::cos(x[0]/2);
    double term1 = 0;
    if ((par[1]*costheta*costheta+par[2])!=0) term1 = par[0]*costheta/(par[1]*costheta*costheta+par[2]);
    // double term1 = par[0]*costheta/(par[1]*costheta*costheta+par[2]);
    double term2 = 0;
    if ((par[4]*costheta*costheta+par[5])!=0) term2 = par[3]*costheta/(par[4]*costheta*costheta+par[5]);
    // double term2 = par[3]*costheta/(par[4]*costheta*costheta+par[5]);
    double term3 = 0;
    if ((par[7]*costheta*costheta+par[8])!=0) term3 = par[6]/(par[7]*costheta*costheta+par[8]);
    // double term3 = par[6]/(par[7]*costheta*costheta+par[8]);
    double pk = term1 + std::sqrt(term2*term2 + term3);

    return pk;
}
