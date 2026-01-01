import { useState } from "react";

function Chat() {
  const [selectedChat, setSelectedChat] = useState(1);
  const [inputMessage, setInputMessage] = useState("");

  // Danh sách người dùng/conversations
  const conversations = [
    {
      id: 1,
      name: "Sarah Johnson",
      avatar: "SJ",
      lastMessage: "That makes sense to me.",
      time: "10:34 AM",
      unread: 2,
      online: true,
      color: "from-green-400 to-blue-500",
    },
    {
      id: 2,
      name: "Michael Chen",
      avatar: "MC",
      lastMessage: "See you tomorrow!",
      time: "Yesterday",
      unread: 0,
      online: false,
      color: "from-purple-400 to-pink-500",
    },
    {
      id: 3,
      name: "Emma Williams",
      avatar: "EW",
      lastMessage: "Thanks for your help!",
      time: "2 days ago",
      unread: 0,
      online: true,
      color: "from-yellow-400 to-orange-500",
    },
    {
      id: 4,
      name: "Study Group",
      avatar: "SG",
      lastMessage: "Meeting at 3 PM today",
      time: "3 days ago",
      unread: 5,
      online: false,
      color: "from-blue-400 to-indigo-500",
    },
    {
      id: 5,
      name: "David Lee",
      avatar: "DL",
      lastMessage: "Great job on the presentation!",
      time: "1 week ago",
      unread: 0,
      online: false,
      color: "from-red-400 to-pink-500",
    },
  ];

  // Messages cho mỗi conversation
  const allMessages = {
    1: [
      {
        id: 1,
        text: "Hi! How are you doing today?",
        sender: "other",
        time: "10:30 AM",
      },
      {
        id: 2,
        text: "I'm doing great! Just working on my English practice.",
        sender: "me",
        time: "10:31 AM",
      },
      {
        id: 3,
        text: "That's awesome! What topic are you studying?",
        sender: "other",
        time: "10:32 AM",
      },
      {
        id: 4,
        text: "I'm learning about phrasal verbs. They're quite challenging!",
        sender: "me",
        time: "10:33 AM",
      },
      {
        id: 5,
        text: "I agree! But practice makes perfect. Keep it up! 💪",
        sender: "other",
        time: "10:34 AM",
      },
    ],
    2: [
      {
        id: 1,
        text: "Hey! Are you coming to the study session?",
        sender: "other",
        time: "Yesterday",
      },
      {
        id: 2,
        text: "Yes, I'll be there at 2 PM",
        sender: "me",
        time: "Yesterday",
      },
      {
        id: 3,
        text: "Perfect! See you tomorrow!",
        sender: "other",
        time: "Yesterday",
      },
    ],
    3: [
      {
        id: 1,
        text: "Could you help me with this grammar question?",
        sender: "other",
        time: "2 days ago",
      },
      {
        id: 2,
        text: "Sure! What do you need help with?",
        sender: "me",
        time: "2 days ago",
      },
      {
        id: 3,
        text: "Thanks for your help!",
        sender: "other",
        time: "2 days ago",
      },
    ],
    4: [
      {
        id: 1,
        text: "Don't forget our meeting today!",
        sender: "other",
        time: "3 days ago",
      },
      {
        id: 2,
        text: "Meeting at 3 PM today",
        sender: "other",
        time: "3 days ago",
      },
    ],
    5: [
      {
        id: 1,
        text: "Great job on the presentation!",
        sender: "other",
        time: "1 week ago",
      },
      { id: 2, text: "Thank you so much!", sender: "me", time: "1 week ago" },
    ],
  };

  const [messages, setMessages] = useState(allMessages);

  const currentConversation = conversations.find((c) => c.id === selectedChat);
  const currentMessages = messages[selectedChat] || [];

  const handleSendMessage = () => {
    if (inputMessage.trim() === "") return;

    const newMessage = {
      id: currentMessages.length + 1,
      text: inputMessage,
      sender: "me",
      time: new Date().toLocaleTimeString("en-US", {
        hour: "2-digit",
        minute: "2-digit",
      }),
    };

    setMessages({
      ...messages,
      [selectedChat]: [...currentMessages, newMessage],
    });
    setInputMessage("");

    // Simulate response
    setTimeout(() => {
      const responses = [
        "That's interesting! Tell me more.",
        "I see what you mean!",
        "Great point! 👍",
        "That makes sense to me.",
        "Thanks for sharing that!",
      ];
      const randomResponse =
        responses[Math.floor(Math.random() * responses.length)];

      const botMessage = {
        id: currentMessages.length + 2,
        text: randomResponse,
        sender: "other",
        time: new Date().toLocaleTimeString("en-US", {
          hour: "2-digit",
          minute: "2-digit",
        }),
      };

      setMessages((prev) => ({
        ...prev,
        [selectedChat]: [...prev[selectedChat], botMessage],
      }));
    }, 1000);
  };

  const handleKeyPress = (e) => {
    if (e.key === "Enter" && !e.shiftKey) {
      e.preventDefault();
      handleSendMessage();
    }
  };

  return (
    <div className="h-screen bg-gray-100 flex">
      {/* Sidebar - Conversations List */}
      <div className="w-80 bg-white border-r border-gray-200 flex flex-col">
        {/* Sidebar Header */}
        <div className="p-4 border-b border-gray-200">
          <div className="flex items-center justify-between mb-4">
            <h2 className="text-xl font-bold text-gray-800">Messages</h2>
          </div>

          {/* Search Bar */}
          <div className="relative">
            <input
              type="text"
              placeholder="Search messages..."
              className="w-full pl-10 pr-4 py-2 bg-gray-100 rounded-lg outline-none focus:ring-2 focus:ring-blue-500 text-sm"
            />
            <svg
              className="w-5 h-5 text-gray-400 absolute left-3 top-2.5"
              fill="none"
              stroke="currentColor"
              viewBox="0 0 24 24"
            >
              <path
                strokeLinecap="round"
                strokeLinejoin="round"
                strokeWidth={2}
                d="M21 21l-6-6m2-5a7 7 0 11-14 0 7 7 0 0114 0z"
              />
            </svg>
          </div>
        </div>

        {/* Conversations List */}
        <div className="flex-1 overflow-y-auto">
          {conversations.map((conv) => (
            <div
              key={conv.id}
              onClick={() => setSelectedChat(conv.id)}
              className={`p-4 border-b border-gray-100 cursor-pointer transition-colors ${
                selectedChat === conv.id
                  ? "bg-blue-50 border-l-4 border-l-blue-600"
                  : "hover:bg-gray-50"
              }`}
            >
              <div className="flex items-center gap-3">
                <div className="relative">
                  <div
                    className={`w-12 h-12 bg-gradient-to-br ${conv.color} rounded-full flex items-center justify-center text-white font-semibold shadow-md`}
                  >
                    {conv.avatar}
                  </div>
                </div>

                <div className="flex-1 min-w-0">
                  <div className="flex items-center justify-between mb-1">
                    <h3 className="font-semibold text-gray-800 text-sm truncate">
                      {conv.name}
                    </h3>
                  </div>
                  <div className="flex items-center justify-between">
                    <p className="text-sm text-gray-600 truncate">
                      {conv.lastMessage}
                    </p>
                  </div>
                </div>
              </div>
            </div>
          ))}
        </div>
      </div>

      {/* Main Chat Area */}
      <div className="flex-1 flex flex-col bg-white">
        {/* Chat Header */}
        <div className="px-6 py-4 border-b border-gray-200 flex items-center justify-between bg-white shadow-sm">
          <div className="flex items-center gap-4">
            <div className="relative">
              <div
                className={`w-12 h-12 bg-gradient-to-br ${currentConversation.color} rounded-full flex items-center justify-center text-white font-semibold shadow-md`}
              >
                {currentConversation.avatar}
              </div>
            </div>
            <div>
              <h2 className="text-lg font-semibold text-gray-800">
                {currentConversation.name}
              </h2>
            </div>
          </div>
        </div>

        {/* Messages Container */}
        <div className="flex-1 overflow-y-auto p-6 bg-gray-50">
          <div className="max-w-4xl mx-auto space-y-4">
            {currentMessages.map((message) => (
              <div
                key={message.id}
                className={`flex ${
                  message.sender === "me" ? "justify-end" : "justify-start"
                }`}
              >
                <div
                  className={`flex gap-3 max-w-xl ${
                    message.sender === "me" ? "flex-row-reverse" : "flex-row"
                  }`}
                >
                  {/* Avatar */}
                  <div
                    className={`w-10 h-10 rounded-full flex items-center justify-center text-white font-semibold flex-shrink-0 shadow-md ${
                      message.sender === "me"
                        ? "bg-gradient-to-br from-blue-500 to-purple-600"
                        : `bg-gradient-to-br ${currentConversation.color}`
                    }`}
                  >
                    {message.sender === "me"
                      ? "ME"
                      : currentConversation.avatar}
                  </div>

                  {/* Message Bubble */}
                  <div
                    className={`flex flex-col ${
                      message.sender === "me" ? "items-end" : "items-start"
                    }`}
                  >
                    <div
                      className={`px-4 py-3 rounded-2xl shadow-sm ${
                        message.sender === "me"
                          ? "bg-gradient-to-r from-blue-600 to-purple-600 text-white rounded-br-none"
                          : "bg-white text-gray-800 rounded-bl-none border border-gray-200"
                      }`}
                    >
                      <p className="text-sm leading-relaxed">{message.text}</p>
                    </div>
                  </div>
                </div>
              </div>
            ))}
          </div>
        </div>

        {/* Input Area */}
        <div className="border-t border-gray-200 px-6 py-4 bg-white">
          <div className="max-w-4xl mx-auto flex gap-3 items-end">
            {/* Emoji Button */}
            <button className="p-3 text-gray-500 hover:bg-gray-100 rounded-full transition-colors flex-shrink-0">
              <svg
                className="w-6 h-6"
                fill="none"
                stroke="currentColor"
                viewBox="0 0 24 24"
              >
                <path
                  strokeLinecap="round"
                  strokeLinejoin="round"
                  strokeWidth={2}
                  d="M14.828 14.828a4 4 0 01-5.656 0M9 10h.01M15 10h.01M21 12a9 9 0 11-18 0 9 9 0 0118 0z"
                />
              </svg>
            </button>

            {/* Input Field */}
            <div className="flex-1 bg-gray-100 rounded-2xl px-4 py-3 flex items-center gap-3">
              <input
                type="text"
                value={inputMessage}
                onChange={(e) => setInputMessage(e.target.value)}
                onKeyPress={handleKeyPress}
                placeholder="Type a message..."
                className="flex-1 bg-transparent outline-none text-gray-800 placeholder-gray-500"
              />
              <button className="text-gray-500 hover:text-gray-700 transition-colors">
                <svg
                  className="w-5 h-5"
                  fill="none"
                  stroke="currentColor"
                  viewBox="0 0 24 24"
                >
                  <path
                    strokeLinecap="round"
                    strokeLinejoin="round"
                    strokeWidth={2}
                    d="M15.172 7l-6.586 6.586a2 2 0 102.828 2.828l6.414-6.586a4 4 0 00-5.656-5.656l-6.415 6.585a6 6 0 108.486 8.486L20.5 13"
                  />
                </svg>
              </button>
            </div>

            {/* Send Button */}
            <button
              onClick={handleSendMessage}
              className="p-3 bg-gradient-to-r from-blue-600 to-purple-600 text-white rounded-full hover:from-blue-700 hover:to-purple-700 transition-all shadow-lg hover:shadow-xl flex-shrink-0"
            >
              <svg
                className="w-6 h-6"
                fill="none"
                stroke="currentColor"
                viewBox="0 0 24 24"
              >
                <path
                  strokeLinecap="round"
                  strokeLinejoin="round"
                  strokeWidth={2}
                  d="M12 19l9 2-9-18-9 18 9-2zm0 0v-8"
                />
              </svg>
            </button>
          </div>
        </div>
      </div>
    </div>
  );
}

export default Chat;
