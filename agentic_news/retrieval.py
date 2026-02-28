import os
from langchain_community.embeddings import OllamaEmbeddings
from langchain_community.vectorstores import Chroma

VECTOR_DB_DIR = os.path.join(os.path.dirname(__file__), ".data", "vector_db")

def get_retriever():
    embeddings = OllamaEmbeddings(model="nomic-embed-text")
    vector_store = Chroma(
        collection_name="policy_docs",
        embedding_function=embeddings,
        persist_directory=VECTOR_DB_DIR
    )
    return vector_store.as_retriever(search_kwargs={"k": 5})

def perform_hybrid_search(query: str, keyword_boost: str = None):
    try:
        embeddings = OllamaEmbeddings(model="nomic-embed-text")
        vector_store = Chroma(
            collection_name="policy_docs",
            embedding_function=embeddings,
            persist_directory=VECTOR_DB_DIR
        )
        results = vector_store.similarity_search_with_score(query, k=5)
        docs = []
        for doc, score in results:
            if score < 1.2:
                docs.append(doc)
    except Exception as e:
        print(f"Error retrieving docs: {e}")
        return []

    if keyword_boost:
        # Simple keyword boosting: items with keyword move to top
        boosted = []
        regular = []
        keyword_lower = keyword_boost.lower()
        for doc in docs:
            if keyword_lower in doc.page_content.lower():
                boosted.append(doc)
            else:
                regular.append(doc)
        docs = boosted + regular
    return docs
