namespace game_store
{
    public interface ILendable
    {
        void Borrow();

        void Return();

        bool IsBorrowed { get; }
    }
}