namespace GameStore;

public sealed class Library
{
    private readonly List<DigitalLicense> _licenses = [];

    public IReadOnlyList<DigitalLicense> Licenses => _licenses;

    public void AddLicense(DigitalLicense license)
    {
        if (_licenses.Any(x => x.BuyerId == license.BuyerId && x.GameId == license.GameId))
            return;

        _licenses.Add(license);
    }
}