# TEMPLATE used for automatic script submission of multiple datasets

from WMCore.Configuration import Configuration
config = Configuration()

config.section_("General")
config.General.requestName = 'DefaultReqName'
config.General.workArea = 'ZPrime_HLT'


config.section_("JobType")
config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'Phase2_L1P2GT_HLT.py' # to produce LLR ntuples or EnrichedMiniAOD according to the RunNtuplizer bool
config.JobType.sendExternalFolder = True #Needed until the PR including the Spring16 ele MVA ID is integrated in CMSSW/cms-data.
config.JobType.maxMemoryMB=8000
#config.JobType.scriptArgs = ['mc=False']
config.JobType.numCores = 4
#config.JobType.inputFiles = ["customizeReRunL1StepForHLTPhase2.py"]

config.section_("Data")
#config.Data.inputDataset = '/DYToLL_M-50_TuneCP5_14TeV-pythia8/Phase2Fall22DRMiniAOD-PU200_125X_mcRun4_realistic_v2-v1/GEN-SIM-DIGI-RAW-MINIAOD'
config.Data.inputDataset = '/ZprimeToEE_M-6000_TuneCP5_14TeV-pythia8/skeshri-DefaultPublishName-37093230e873dcbca290a85c75b7a39e/USER'
#config.Data.inputDBS = 'global'
config.Data.inputDBS = 'phys03'
#config.Data.splitting = 'Automatic'
#config.Data.splitting = 'FileBased'
config.Data.splitting = 'EventAwareLumiBased'
config.Data.unitsPerJob = 100 #number of events per jobs # 18K FOR SINGLE ELE, 10k for others, 28K for muons
config.Data.totalUnits = 200 #number of event
config.Data.publication = True
config.Data.outputDatasetTag = 'DefaultPublishName'

#private 2K cores
#config.section_("Debug")
#config.Debug.extraJDL = [ '+DESIRED_Sites="T3_IT_Opportunistic_hnsci"','+JOB_CMSSite="T3_IT_Opportunistic_hnsci"','+AccountingGroup="highprio.spiga"' ]
config.section_("Site")
# PARIGI
config.Site.storageSite = 'T3_CH_CERNBOX'
config.Site.ignoreGlobalBlacklist = True
config.Data.outLFNDirBase = '/store/user/skeshri/HLT_Egamma_ntuple/RelVal/ZPrime2025_HLT/'

