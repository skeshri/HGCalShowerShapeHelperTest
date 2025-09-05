// -*- C++ -*-
//
// Package:    TestHGCAL/HGCalShowerShapeHelperTest
// Class:      HGCalShowerShapeHelperTest
//
/**\class HGCalShowerShapeHelperTest HGCalShowerShapeHelperTest.cc TestHGCAL/HGCalShowerShapeHelperTest/plugins/HGCalShowerShapeHelperTest.cc

 Description: [one line class summary]

 Implementation:
     [Notes on implementation]
*/
//
// Original Author:  Sumit Keshri
//         Created:  Fri, 30 Aug 2024 09:48:02 GMT
//
//

// system include files
#include <memory>
#include <vector>
// HGCalShowerShapeHelperTest.cc
#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/one/EDAnalyzer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/ParameterSet/interface/ParameterSet.h"
#include "DataFormats/HGCRecHit/interface/HGCRecHitCollections.h"      // HGCAL RecHits
#include "Geometry/Records/interface/CaloGeometryRecord.h"             // CaloGeometry record
#include "Geometry/CaloGeometry/interface/CaloGeometry.h"              // CaloGeometry
#include "RecoEgamma/EgammaTools/interface/HGCalShowerShapeHelper.h"   // HGCal shower shape helper
#include "RecoEgamma/EgammaTools/interface/EgammaHGCALIDParamDefaults.h"
#include "DataFormats/EgammaReco/interface/SuperCluster.h"
#include "DataFormats/RecoCandidate/interface/RecoEcalCandidate.h"
#include "DataFormats/RecoCandidate/interface/RecoEcalCandidateFwd.h"
#include "DataFormats/RecoCandidate/interface/RecoCandidate.h"
#include "DataFormats/RecoCandidate/interface/RecoEcalCandidateIsolation.h"
#include "FWCore/ServiceRegistry/interface/Service.h"
#include "CommonTools/UtilAlgos/interface/TFileService.h"


#include "TTree.h"


class HGCalShowerShapeHelperTest : public edm::one::EDAnalyzer<> {
public:
    explicit HGCalShowerShapeHelperTest(const edm::ParameterSet&);
    ~HGCalShowerShapeHelperTest() override = default;
    void beginJob() override;

private:
    void analyze(const edm::Event&, const edm::EventSetup&) override;
    edm::EDGetTokenT<reco::RecoEcalCandidateCollection> ecalCandsToken_;
    edm::EDGetTokenT<edm::ValueMap<float>> sigmaEtaEtaToken_;
    edm::EDGetTokenT<reco::PFRecHitCollection> hgcalRecHitToken_;
    edm::EDGetTokenT<std::vector<reco::SuperCluster>> sc_;
    HGCalShowerShapeHelper showerShapeHelper;
    edm::EDGetTokenT<reco::RecoEcalCandidateIsolationMap> sigma2xxToken_;
    edm::EDGetTokenT<reco::RecoEcalCandidateIsolationMap> sigma2yyToken_;
    edm::EDGetTokenT<reco::RecoEcalCandidateIsolationMap> sigma2zzToken_;
    edm::EDGetTokenT<reco::RecoEcalCandidateIsolationMap> sigma2xyToken_;
    edm::EDGetTokenT<reco::RecoEcalCandidateIsolationMap> sigma2yzToken_;
    edm::EDGetTokenT<reco::RecoEcalCandidateIsolationMap> sigma2zxToken_;
    edm::EDGetTokenT<reco::RecoEcalCandidateIsolationMap> sigma2uuToken_;
    edm::EDGetTokenT<reco::RecoEcalCandidateIsolationMap> sigma2vvToken_;
    edm::EDGetTokenT<reco::RecoEcalCandidateIsolationMap> sigma2wwToken_;
    TTree* tree_;
    std::vector<float> sigma2xx_;
    std::vector<float> sigma2yy_;
    std::vector<float> sigma2zz_;
    std::vector<float> sigma2xy_;
    std::vector<float> sigma2yz_;
    std::vector<float> sigma2zx_;
    std::vector<float> sigma2uu_;
    std::vector<float> sigma2vv_;
    std::vector<float> sigma2ww_;
    std::vector<float> pt_;
    std::vector<float> eta_;
    std::vector<float> phi_;

};

HGCalShowerShapeHelperTest::HGCalShowerShapeHelperTest(const edm::ParameterSet& iConfig):
    showerShapeHelper(consumesCollector())
{
    // Initialize the token to retrieve RecHits from the event

    ecalCandsToken_     = consumes<reco::RecoEcalCandidateCollection>(iConfig.getParameter<edm::InputTag>("ecalCandidateSrc"));
    hgcalRecHitToken_ = consumes<reco::PFRecHitCollection>(iConfig.getParameter<edm::InputTag>("recHits"));
    sc_ = consumes<std::vector<reco::SuperCluster>>(iConfig.getParameter<edm::InputTag>("superCluster"));
    sigma2xxToken_   = consumes<reco::RecoEcalCandidateIsolationMap>(iConfig.getParameter<edm::InputTag>("sigma2xx"));
    sigma2yyToken_   = consumes<reco::RecoEcalCandidateIsolationMap>(iConfig.getParameter<edm::InputTag>("sigma2yy"));
    sigma2zzToken_   = consumes<reco::RecoEcalCandidateIsolationMap>(iConfig.getParameter<edm::InputTag>("sigma2zz"));
    sigma2xyToken_   = consumes<reco::RecoEcalCandidateIsolationMap>(iConfig.getParameter<edm::InputTag>("sigma2xy"));
    sigma2yzToken_   = consumes<reco::RecoEcalCandidateIsolationMap>(iConfig.getParameter<edm::InputTag>("sigma2yz"));
    sigma2zxToken_   = consumes<reco::RecoEcalCandidateIsolationMap>(iConfig.getParameter<edm::InputTag>("sigma2zx"));
    sigma2uuToken_   = consumes<reco::RecoEcalCandidateIsolationMap>(iConfig.getParameter<edm::InputTag>("sigma2uu"));
    sigma2vvToken_   = consumes<reco::RecoEcalCandidateIsolationMap>(iConfig.getParameter<edm::InputTag>("sigma2vv"));
    sigma2wwToken_   = consumes<reco::RecoEcalCandidateIsolationMap>(iConfig.getParameter<edm::InputTag>("sigma2ww"));
}

void HGCalShowerShapeHelperTest::beginJob() {
  edm::Service<TFileService> fs;
  tree_ = fs->make<TTree>("Events", "Event tree");

  tree_->Branch("sigma2xx", &sigma2xx_);
  tree_->Branch("sigma2yy", &sigma2yy_);
  tree_->Branch("sigma2zz", &sigma2zz_);
  tree_->Branch("sigma2xy", &sigma2xy_);
  tree_->Branch("sigma2yz", &sigma2yz_);
  tree_->Branch("sigma2zx", &sigma2zx_);
  tree_->Branch("sigma2uu", &sigma2uu_);
  tree_->Branch("sigma2vv", &sigma2vv_);
  tree_->Branch("sigma2ww", &sigma2ww_);
  tree_->Branch("pt", &pt_);
  tree_->Branch("eta", &eta_);
  tree_->Branch("phi", &phi_);
}


void HGCalShowerShapeHelperTest::analyze(const edm::Event& iEvent, const edm::EventSetup& iSetup)
{

    // clear vectors
    sigma2xx_.clear();
    sigma2yy_.clear();
    sigma2zz_.clear();
    sigma2xy_.clear();
    sigma2yz_.clear();
    sigma2zx_.clear();
    sigma2uu_.clear();
    sigma2vv_.clear();
    sigma2ww_.clear();
    pt_.clear();
    eta_.clear();
    phi_.clear();



    // Get the candidates
    edm::Handle<reco::RecoEcalCandidateCollection> ecalCands;
    iEvent.getByToken(ecalCandsToken_, ecalCands);
    edm::Handle<reco::RecoEcalCandidateIsolationMap> sigma2xxHandle;
    iEvent.getByToken(sigma2xxToken_, sigma2xxHandle);
    edm::Handle<reco::RecoEcalCandidateIsolationMap> sigma2yyHandle;
    iEvent.getByToken(sigma2yyToken_, sigma2yyHandle);
    edm::Handle<reco::RecoEcalCandidateIsolationMap> sigma2zzHandle;
    iEvent.getByToken(sigma2zzToken_, sigma2zzHandle);
    edm::Handle<reco::RecoEcalCandidateIsolationMap> sigma2xyHandle;
    iEvent.getByToken(sigma2xyToken_, sigma2xyHandle);
    edm::Handle<reco::RecoEcalCandidateIsolationMap> sigma2yzHandle;
    iEvent.getByToken(sigma2yzToken_, sigma2yzHandle);
    edm::Handle<reco::RecoEcalCandidateIsolationMap> sigma2zxHandle;
    iEvent.getByToken(sigma2zxToken_, sigma2zxHandle);
    edm::Handle<reco::RecoEcalCandidateIsolationMap> sigma2uuHandle;
    iEvent.getByToken(sigma2uuToken_, sigma2uuHandle);
    edm::Handle<reco::RecoEcalCandidateIsolationMap> sigma2vvHandle;
    iEvent.getByToken(sigma2vvToken_, sigma2vvHandle);
    edm::Handle<reco::RecoEcalCandidateIsolationMap> sigma2wwHandle;
    iEvent.getByToken(sigma2wwToken_, sigma2wwHandle);
  // Get all ValueMaps
    for (size_t i = 0; i < ecalCands->size(); ++i) {
    const auto& cand = ecalCands->at(i);
    const reco::RecoEcalCandidateRef candRef(ecalCands, i);
    float xx = (*sigma2xxHandle)[candRef];
    float yy = (*sigma2yyHandle)[candRef];
    float zz = (*sigma2zzHandle)[candRef];
    float xy = (*sigma2xyHandle)[candRef];
    float yz = (*sigma2yzHandle)[candRef];
    float zx = (*sigma2zxHandle)[candRef];
    float vv = (*sigma2uuHandle)[candRef];
    float uu = (*sigma2vvHandle)[candRef];
    float ww = (*sigma2wwHandle)[candRef];

    //std::cout << "Candidate pt=" << cand.pt()  << ", xx=" << xx  << ", yy=" << yy  << ", zz=" << zz  << ", xy=" << xy  << ", yz=" << yz  << ", zx=" << zx  << ", uu=" << uu << ", vv=" << vv << ", ww=" << ww<<std::endl;
    sigma2xx_.push_back(xx);
    sigma2yy_.push_back(yy);
    sigma2zz_.push_back(zz);
    sigma2xy_.push_back(xy);
    sigma2yz_.push_back(yz);
    sigma2zx_.push_back(zx);
    sigma2uu_.push_back(uu);
    sigma2vv_.push_back(vv);
    sigma2ww_.push_back(ww);
    pt_.push_back(cand.pt());
    eta_.push_back(cand.eta());
    phi_.push_back(cand.phi());
  }

  tree_->Fill();

}

// Define this as a plug-in
DEFINE_FWK_MODULE(HGCalShowerShapeHelperTest);

