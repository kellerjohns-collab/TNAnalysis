try:
    from rucio.client.didclient import DIDClient
    try:
        RucioDID = DIDClient()
    except Exception:
        exit('Failed to get DIDClient')

    from rucio.client.replicaclient import ReplicaClient
    try:
        RucioReplica = ReplicaClient()
    except Exception:
        exit('Failed to get ReplicaClient')
except Exception:
    exit('Please first setup rucio')
