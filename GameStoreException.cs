using System;

namespace game_store
{
    public class GameStoreException : Exception
    {
        public GameStoreException(string message) : base(message)
        {
        }
    }
}