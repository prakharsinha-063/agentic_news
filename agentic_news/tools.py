import feedparser
from langchain_core.tools import tool
from retrieval import perform_hybrid_search

@tool
def lookup_policy_docs(query: str, keyword_boost: str = None) -> str:
    """Useful to lookup information from local policy documents using Vector Search.
    Optionally provide a keyword_boost to prioritize certain terms in the results.
    """
    docs = perform_hybrid_search(query, keyword_boost)
    if not docs:
        return f"I searched the PDF for {query} but found no matches."
    return "\n\n".join([d.page_content for d in docs])

@tool
def web_search_stub(query: str) -> str:
    """A stub web search tool that returns simulated online data for the query."""
    return f"Simulated web search findings for '{query}': Significant developments and ongoing policy discussions have been observed recently in this sector."

@tool
def rss_feed_search(query: str) -> str:
    """Fetches the latest news from RSS feeds to provide real-time updates."""
    url = "https://news.ycombinator.com/rss"
    try:
        feed = feedparser.parse(url)
        results = []
        for entry in feed.entries[:5]:
            results.append(f"- Title: {entry.title}\n  Link: {entry.link}")
        if not results:
            return "No recent news found on RSS feeds."
        return "\n".join(results)
    except Exception as e:
        return f"Error retrieving RSS feeds: {e}"
