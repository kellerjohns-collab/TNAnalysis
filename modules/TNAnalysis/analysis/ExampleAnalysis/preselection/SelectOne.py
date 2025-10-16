from TNAnalysis.enums import Fill, LeptonChannel, LeptonSign, Quantity, Trigger
from TNAnalysis.config import JobConfigBase, Range, Variation

from ExampleAnalysis.common import SamplesPreselection


class JobConfig(JobConfigBase):
    disableFakes = True
    minJets = 3
    fillMode = Fill.SingleLeptonPreselection
    triggerType = Trigger.SingleLepton
    channels = [
        LeptonChannel.SingleLepton,
    ]
    variations = [
        Variation('preselection', LeptonSign.AnySign, ranges=[
            Range(Quantity.NBJets, 1, 'inf'),
            Range(Quantity.Ptl1, 28, 'inf'),
        ]),
    ]
    samples = SamplesPreselection
