from TNAnalysis.enums import ChargeFlip, Fill, LeptonChannel, LeptonSign, Quantity, Trigger
from TNAnalysis.config import JobConfigBase, Range, Variation

from ExampleAnalysis.common import SamplesPreselection


class JobConfig(JobConfigBase):
    disableFakes = True
    fillMode = Fill.DiLeptonPreselection
    triggerType = Trigger.SingleLepton
    chargeFlipMode = ChargeFlip.Disabled
    channels = [
        LeptonChannel.DiLepton,
    ]
    variations = [
        Variation('preselection', LeptonSign.AnySign, ranges=[
            Range(Quantity.NBJets, 2, 'inf'),
        ]),
    ]
    samples = SamplesPreselection
