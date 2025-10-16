from TNAnalysis.config import Sample
from TNAnalysis.enums import Color

# Groupped
DrellYan = Sample('Zjets', 'Drell-Yan', Color.Yellow, Color.Yellow)
Diboson = Sample('diboson', 'Diboson', Color.Blue, Color.Blue)
Multiboson = Sample('multiboson', 'Multiboson', Color.Gray, Color.Gray)
WJets = Sample('Wjets', 'W+jets', Color.Orange, Color.Orange)
WJets_allhad = Sample('Wjets_allhad', 'W+jets (allhad)', Color.Orange, Color.Orange)
WJets_fakes = Sample('Wjets', 'W+jets', Color.Orange, Color.Orange,
                     fake_composition_only=True)

Vgamma_fakes = Sample('Vgamma', 'V+#gamma', Color.Pink, Color.Pink,
                      fake_composition_only=True)
Dijet = Sample('dijet', 'QCD', Color.Pink, Color.Pink)
Dijet_bb = Sample('dijet_bb', 'QCD', Color.Pink, Color.Pink)
Dijet_fakes = Sample('dijet', 'QCD', Color.Pink, Color.Pink,
                     fake_composition_only=True)

# Special
Fakes = Sample('fakes', 'Mis-ID lep.', Color.Pink, Color.Pink,
               in_public_results=False)

# Individual
DrellYan_heavy = Sample('Zjets_heavy', 'Drell-Yan (heavy)',
                        Color.Yellow, Color.Yellow)
DrellYan_light = Sample('Zjets_light', 'Drell-Yan (light)',
                        Color.Yellow, Color.Yellow)
DrellYan_allhad = Sample('Zjets_allhad', 'Drell-Yan (allhad)',
                         Color.Yellow, Color.Yellow)
DrellYan_bb = Sample('Zjets_bb', 'Drell-Yan (bb)',
                     Color.Yellow, Color.Yellow)

Top_ttbar_inclusive = Sample('ttbar_inclusive', 't#bar{t}^{}',
                             Color.Green, Color.Green)
Top_ttbar_inclusive_fast = Sample('ttbar_inclusive_fast', 't#bar{t}^{}',
                                  Color.Green, Color.Green,
                                  theory_only=True)
Top_ttbar_inclusive_hdamp_fast = Sample('ttbar_inclusive_hdamp_fast', 't#bar{t}^{}',
                                        Color.Green, Color.Green,
                                        theory_only=True)
Top_ttbar_inclusive_pThard_fast = Sample('ttbar_inclusive_pThard_fast', 't#bar{t}^{}',
                                         Color.Green, Color.Green,
                                         theory_only=True)
Top_ttbar_inclusive_madspin_fast = Sample('ttbar_inclusive_madspin_fast', 't#bar{t}^{}',
                                          Color.Green, Color.Green,
                                          theory_only=True)
Top_ttbar_inclusive_Trec_fast = Sample('ttbar_inclusive_Trec_fast', 't#bar{t}^{}',
                                       Color.Green, Color.Green,
                                       theory_only=True)
Top_ttbar_inclusive_aMcAtNlo_fast = Sample('ttbar_inclusive_aMcAtNlo_fast', 't#bar{t}^{}',
                                           Color.Green, Color.Green,
                                           theory_only=True)
Top_ttbar_inclusive_Herwig71_fast = Sample('ttbar_inclusive_Herwig71_fast', 't#bar{t}^{}',
                                           Color.Green, Color.Green,
                                           theory_only=True)
Top_ttbar_inclusive_mtop169_fast = Sample('ttbar_inclusive_mtop169_fast', 't#bar{t}^{}',
                                          Color.Green, Color.Green,
                                          theory_only=True)
Top_ttbar_inclusive_mtop172_fast = Sample('ttbar_inclusive_mtop172_fast', 't#bar{t}^{}',
                                          Color.Green, Color.Green,
                                          theory_only=True)
Top_ttbar_inclusive_mtop173_fast = Sample('ttbar_inclusive_mtop173_fast', 't#bar{t}^{}',
                                          Color.Green, Color.Green,
                                          theory_only=True)
Top_ttbar_inclusive_mtop176_fast = Sample('ttbar_inclusive_mtop176_fast', 't#bar{t}^{}',
                                          Color.Green, Color.Green,
                                          theory_only=True)
Top_ttbar_inclusive_MiNNLO_stable = Sample('ttbar_inclusive_MiNNLO_stable', 't#bar{t}^{}',
                                           Color.Green, Color.Green,
                                           theory_only=True)
Top_ttbar_inclusive_MiNNLO_test = Sample('ttbar_inclusive_MiNNLO_test', 't#bar{t}^{}',
                                         Color.Green, Color.Green,
                                         theory_only=True)
Top_ttbar_inclusive_MiNNLO_test_alt = Sample('ttbar_inclusive_MiNNLO_test_alt', 't#bar{t}^{}',
                                             Color.Green, Color.Green,
                                             theory_only=True)
Top_ttbar_enhanced = Sample('ttbar_enhanced', 't#bar{t}^{}',
                            Color.Green, Color.Green)
Top_ttbar_enhanced_fast = Sample('ttbar_enhanced_fast', 't#bar{t}^{}',
                                 Color.Green, Color.Green,
                                 theory_only=True)
Top_ttbar_enhanced_hdamp_fast = Sample('ttbar_enhanced_hdamp_fast', 't#bar{t}^{}',
                                       Color.Green, Color.Green,
                                       theory_only=True)
Top_ttbar_enhanced_pThard_fast = Sample('ttbar_enhanced_pThard_fast', 't#bar{t}^{}',
                                        Color.Green, Color.Green,
                                        theory_only=True)
Top_ttbar_enhanced_madspin_fast = Sample('ttbar_enhanced_madspin_fast', 't#bar{t}^{}',
                                         Color.Green, Color.Green,
                                         theory_only=True)
Top_ttbar_enhanced_Trec_fast = Sample('ttbar_enhanced_Trec_fast', 't#bar{t}^{}',
                                      Color.Green, Color.Green,
                                      theory_only=True)
Top_ttbar_enhanced_aMcAtNlo_fast = Sample('ttbar_enhanced_aMcAtNlo_fast', 't#bar{t}^{}',
                                          Color.Green, Color.Green,
                                          theory_only=True)
Top_ttbar_enhanced_Herwig71_fast = Sample('ttbar_enhanced_Herwig71_fast', 't#bar{t}^{}',
                                          Color.Green, Color.Green,
                                          theory_only=True)
Top_ttbar_enhanced_mtop169_fast = Sample('ttbar_enhanced_mtop169_fast', 't#bar{t}^{}',
                                         Color.Green, Color.Green,
                                         theory_only=True)
Top_ttbar_enhanced_mtop172_fast = Sample('ttbar_enhanced_mtop172_fast', 't#bar{t}^{}',
                                         Color.Green, Color.Green,
                                         theory_only=True)
Top_ttbar_enhanced_mtop173_fast = Sample('ttbar_enhanced_mtop173_fast', 't#bar{t}^{}',
                                         Color.Green, Color.Green,
                                         theory_only=True)
Top_ttbar_enhanced_mtop176_fast = Sample('ttbar_enhanced_mtop176_fast', 't#bar{t}^{}',
                                         Color.Green, Color.Green,
                                         theory_only=True)
Top_ttbar_enhanced_MiNNLO_stable = Sample('ttbar_enhanced_MiNNLO_stable', 't#bar{t}^{}',
                                          Color.Green, Color.Green,
                                          theory_only=True)
Top_ttbar_enhanced_MiNNLO_test = Sample('ttbar_enhanced_MiNNLO_test', 't#bar{t}^{}',
                                        Color.Green, Color.Green,
                                        theory_only=True)
Top_ttbar_enhanced_MiNNLO_test_alt = Sample('ttbar_enhanced_MiNNLO_test_alt', 't#bar{t}^{}',
                                            Color.Green, Color.Green,
                                            theory_only=True)
Top_ttbar_inclusive_sliced_HT = Sample('ttbar_inclusive_sliced_HT', 't#bar{t}^{}',
                                       Color.Green, Color.Green)
Top_ttbar_inclusive_sliced_MET = Sample('ttbar_inclusive_sliced_MET', 't#bar{t}^{}',
                                        Color.Green, Color.Green)
Top_ttbar_dilepton = Sample('ttbar_dilepton', 't#bar{t}^{}',
                            Color.Green, Color.Green)
Top_single_inclusive_DR_dyn = Sample('singletop_inclusive_DR_dyn', 'Single top',
                                     Color.GreenDarker, Color.GreenDarker)
Top_single_inclusive_DS_dyn = Sample('singletop_inclusive_DS_dyn', 'Single top (DS)',
                                     Color.PinkDarker, Color.PinkDarker)
Top_single_inclusive_Wt_DR = Sample('singletop_inclusive_Wt_DR', 'tW (DRF)',
                                    Color.RedDarker, Color.RedDarker,
                                    alternative_suffix='(DRF)',
                                    theory_only=True)
Top_single_inclusive_Wt_DR_altD = Sample('singletop_inclusive_Wt_DR', 'tW (DRF)',
                                         Color.RedDarker, Color.RedDarker,
                                         is_alternative_to='singletop_inclusive_Wt_DR_dyn',
                                         alternative_suffix='(DRF)')
Top_single_inclusive_Wt_DR_dyn = Sample('singletop_inclusive_Wt_DR_dyn', 'tW (DR)',
                                        Color.GreenDarker, Color.GreenDarker,
                                        alternative_suffix='(DR)')
Top_single_inclusive_Wt_DR_dyn_alt = Sample('singletop_inclusive_Wt_DR_dyn', 'tW (DR)',
                                            Color.GreenDarker, Color.GreenDarker,
                                            is_alternative_to='singletop_inclusive_Wt_DR',
                                            alternative_suffix='(DR)')
Top_single_inclusive_Wt_DS = Sample('singletop_inclusive_Wt_DS', 'tW (DSF)',
                                    Color.BlueDarker, Color.BlueDarker,
                                    theory_only=True)
Top_single_inclusive_Wt_DS_alt = Sample('singletop_inclusive_Wt_DS', 'tW (DSF)',
                                        Color.BlueDarker, Color.BlueDarker,
                                        is_alternative_to='singletop_inclusive_Wt_DR',
                                        alternative_suffix='(DSF)')
Top_single_inclusive_Wt_DS_altD = Sample('singletop_inclusive_Wt_DS', 'tW (DSF)',
                                         Color.BlueDarker, Color.BlueDarker,
                                         is_alternative_to='singletop_inclusive_Wt_DR_dyn',
                                         alternative_suffix='(DSF)')
Top_single_inclusive_Wt_DS_dyn = Sample('singletop_inclusive_Wt_DS_dyn', 'tW (DS)',
                                        Color.PinkDarker, Color.PinkDarker)
Top_single_inclusive_Wt_DS_dyn_alt = Sample('singletop_inclusive_Wt_DS_dyn', 'tW (DS)',
                                            Color.PinkDarker, Color.PinkDarker,
                                            is_alternative_to='singletop_inclusive_Wt_DR',
                                            alternative_suffix='(DS)')
Top_single_inclusive_Wt_DS_dyn_altD = Sample('singletop_inclusive_Wt_DS_dyn', 'tW (DS)',
                                             Color.PinkDarker, Color.PinkDarker,
                                             is_alternative_to='singletop_inclusive_Wt_DR_dyn',
                                             alternative_suffix='(DS)')
Top_single_inclusive_Wt_DR_fast = Sample('singletop_inclusive_Wt_DR_fast', 'tW (DRF)',
                                         Color.BlueDarker, Color.BlueDarker,
                                         theory_only=True)
Top_single_inclusive_Wt_DR_dyn_fast = Sample('singletop_inclusive_Wt_DR_dyn_fast', 'tW (DR)',
                                             Color.GreenDarker, Color.GreenDarker,
                                             theory_only=True)
Top_single_inclusive_Wt_DR_dyn_hdamp_fast = Sample('singletop_inclusive_Wt_DR_dyn_hdamp_fast', 'tW (DR)',
                                                   Color.OrangeDarker, Color.OrangeDarker,
                                                   theory_only=True)
Top_single_inclusive_Wt_DR_dyn_pThard_fast = Sample('singletop_inclusive_Wt_DR_dyn_pThard_fast', 'tW (DR)',
                                                    Color.CyanDarker, Color.CyanDarker,
                                                    theory_only=True)
Top_single_inclusive_Wt_DR_dyn_madspin = Sample('singletop_inclusive_Wt_DR_dyn_madspin', 'tW (DR)',
                                                Color.OrangeDarker, Color.OrangeDarker,
                                                theory_only=True)
Top_single_inclusive_Wt_DR_dyn_Trec = Sample('singletop_inclusive_Wt_DR_dyn_Trec', 'tW (DR)',
                                             Color.OrangeDarker, Color.OrangeDarker,
                                             theory_only=True)
Top_single_inclusive_Wt_DR_aMcAtNlo_fast = Sample('singletop_inclusive_Wt_DR_aMcAtNlo_fast', 'tW (DRF)',
                                                  Color.CyanDarker, Color.CyanDarker,
                                                  theory_only=True)
Top_single_inclusive_Wt_DR_Herwig71_fast = Sample('singletop_inclusive_Wt_DR_Herwig71_fast', 'tW (DRF)',
                                                  Color.OrangeDarker, Color.OrangeDarker,
                                                  theory_only=True)
Top_single_inclusive_Wt_DR_dyn_Herwig72_fast = Sample('singletop_inclusive_Wt_DR_dyn_Herwig72_fast', 'tW (DR)',
                                                      Color.OrangeDarker, Color.OrangeDarker,
                                                      theory_only=True)
Top_single_inclusive_Wt_DR_dyn_mtop169_fast = Sample('singletop_inclusive_Wt_DR_dyn_mtop169_fast', 'tW (DR)',
                                                     Color.OrangeDarker, Color.OrangeDarker,
                                                     theory_only=True)
Top_single_inclusive_Wt_DR_dyn_mtop172_fast = Sample('singletop_inclusive_Wt_DR_dyn_mtop172_fast', 'tW (DR)',
                                                     Color.OrangeDarker, Color.OrangeDarker,
                                                     theory_only=True)
Top_single_inclusive_Wt_DR_dyn_mtop173_fast = Sample('singletop_inclusive_Wt_DR_dyn_mtop173_fast', 'tW (DR)',
                                                     Color.OrangeDarker, Color.OrangeDarker,
                                                     theory_only=True)
Top_single_inclusive_Wt_DR_dyn_mtop176_fast = Sample('singletop_inclusive_Wt_DR_dyn_mtop176_fast', 'tW (DR)',
                                                     Color.OrangeDarker, Color.OrangeDarker,
                                                     theory_only=True)
Top_single_inclusive_noWt = Sample('singletop_inclusive_noWt', 'Other t',
                                   Color.Purple, Color.Purple)
Top_single_inclusive_noWt_fast = Sample('singletop_inclusive_noWt_fast', 'Other t',
                                        Color.Purple, Color.Purple,
                                        theory_only=True)
Top_single_inclusive_noWt_aMcAtNlo_fast = Sample('singletop_inclusive_noWt_aMcAtNlo_fast', 'Other t',
                                                 Color.Purple, Color.Purple,
                                                 theory_only=True)
Top_single_inclusive_noWt_Herwig70_fast = Sample('singletop_inclusive_noWt_Herwig70_fast', 'Other t',
                                                 Color.Purple, Color.Purple,
                                                 theory_only=True)
Top_single_dilepton_DR_dyn = Sample('singletop_dilepton_DR_dyn', 'Single top',
                                    Color.PinkDarker, Color.PinkDarker)
Top_single_dilepton_Wt_DR_dyn = Sample('singletop_dilepton_Wt_DR_dyn', 'tW (DR)',
                                       Color.GreenDarker, Color.GreenDarker)

Top_other = Sample("othertop", "Rare top", Color.Red, Color.Red)
Top_rare = Sample('raretop', 'Rare top', Color.Red, Color.Red)
Top_ttX = Sample('ttX', 't#bar{t}X', Color.Red, Color.Red)

ttH_inclusive = Sample('ttH_inclusive', 't#bar{t}H', Color.Red, Color.Red)
VH_inclusive = Sample('VH_inclusive', 'VH', Color.Red, Color.Red)
