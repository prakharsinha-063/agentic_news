from typing import TypedDict, Annotated, Sequence
import operator
from langchain_core.messages import BaseMessage, HumanMessage, SystemMessage
from langchain_community.chat_models import ChatOllama
from langgraph.graph import StateGraph, END
from langgraph.checkpoint.memory import MemorySaver

from tools import lookup_policy_docs, web_search_stub, rss_feed_search
from memory_store import check_memory, add_memory
from langgraph.prebuilt import create_react_agent

class AgentState(TypedDict):
    topic: str
    memory_covered: str
    research_results: Annotated[list[str], operator.add]
    analysis: str
    draft: str
    human_feedback: str

try:
    llm = ChatOllama(model="llama3.2:3b", temperature=0)
    # llm = ChatOllama(model="llama3.1:8b-instruct", temperature=0)
except Exception as e:
    print(f"Error initializing ChatOllama: {e}")
    llm = None

tools = [lookup_policy_docs, web_search_stub, rss_feed_search]

def memory_node(state: AgentState):
    topic = state["topic"]
    try:
        mem = check_memory(topic)
    except Exception as e:
        print(f"Error checking memory: {e}")
        mem = ""
    return {"memory_covered": mem}

# def researcher_node(state: AgentState):
#     topic = state["topic"]
#     mem = state.get("memory_covered", "")
#     feedback = state.get("human_feedback", "")
#     existing_research = state.get("research_results", [])
    
#     if not llm:
#         return {"research_results": ["Error: LLM not available."]}
        
#     try:
#         # Create a ReAct agent to use tools
#         research_agent = create_react_agent(llm, tools=tools)
        
#         prompt = f"Research the following topic: {topic}. Use your tools to gather information."
        
#         if existing_research and feedback:
#              prompt += f"\n\nYou already found some information previously.\nThe user requested: '{feedback}'. Generate a NEW, MORE SPECIFIC search query to find this missing information."
#         elif mem:
#              prompt += f"\nNote: It was previously covered: {mem}. Focus on NEW developments."
             
#         result = research_agent.invoke({"messages": [HumanMessage(content=prompt)]})
#         research_data = result["messages"][-1].content
#         return {"research_results": [research_data]}
#     except Exception as e:
#         print(f"Error in researcher node: {e}")
#         return {"research_results": [f"Error during research: {str(e)}"]}

def researcher_node(state: AgentState):
    topic = state["topic"]
    feedback = state.get("human_feedback", "")

    try:
        # Force query
        query = topic if not feedback else feedback

        # 🔥 DIRECTLY CALL TOOL (no agent reasoning)
        pdf_data = lookup_policy_docs.invoke({"query": query})

        web_data = web_search_stub.invoke({"query": query})

        rss_data = rss_feed_search.invoke({"query": query})

        combined = f"""
PDF RESULTS:
{pdf_data}

WEB RESULTS:
{web_data}

NEWS:
{rss_data}
"""

        return {"research_results": [combined]}

    except Exception as e:
        return {"research_results": [f"Research failed: {e}"]}


# def researcher_node(state: AgentState):
#     topic = state["topic"]
#     mem = state.get("memory_covered", "")
#     feedback = state.get("human_feedback", "")
#     existing_research = state.get("research_results", [])

#     if not llm:
#         return {"research_results": ["Error: LLM not available."]}

#     try:
#         research_agent = create_react_agent(llm, tools=tools)

#         prompt = f"Research the following topic: {topic}. Use your tools to gather information."

#         if existing_research and feedback:
#             prompt += f"\nUser requested: '{feedback}'. Find missing information."
#         elif mem:
#             prompt += f"\nPreviously covered: {mem}. Focus on new developments."

#         # result = research_agent.invoke({"messages": [HumanMessage(content=prompt)]})
#         result = research_agent.invoke({"input": prompt})
#         print("\n========= AGENT RAW RESULT =========")
#         print(result)
#         print("=====================================")

#         print("DEBUG:", result)

#         if isinstance(result, dict):
#             if "messages" in result:
#                 research_data = result["messages"][-1].content
#             elif "output" in result:
#                 research_data = result["output"]
#             else:
#                 research_data = str(result)
#         else:
#             research_data = str(result)

#         return {"research_results": [research_data]}

#     except Exception as e:
#         print("Error in researcher node:", e)
#         return {"research_results": [f"Error during research: {str(e)}"]}

def analyst_node(state: AgentState):
    if not llm:
        return {"analysis": "Error: LLM not available."}
        
    try:
        research_results = state.get("research_results", [])
        if not research_results:
             research_results = []
        data = "\n".join(research_results)
        prompt = f"Analyze this data and create structured insights:\n{data}"
        response = llm.invoke([SystemMessage(content="You are an Analyst."), HumanMessage(content=prompt)])
        return {"analysis": response.content}
    except Exception as e:
        print(f"Error in analyst node: {e}")
        return {"analysis": f"Analysis failed: {str(e)}"}

def writer_node(state: AgentState):
    if not llm:
        return {"draft": "Error: LLM not available."}
        
    try:
        analysis = state.get("analysis", "")
        prompt = f"Write a professional newsletter in 'Good HTML' based on this analysis. Do NOT use markdown code blocks, just output pure HTML code. Focus on readability, add headers and lists. Analysis:\n{analysis}"
        response = llm.invoke([SystemMessage(content="You are an expert HTML Writer. Output only HTML."), HumanMessage(content=prompt)])
        return {"draft": response.content}
    except Exception as e:
        print(f"Error in writer node: {e}")
        return {"draft": f"<html><body><p>Error in HTML generation: {str(e)}</p></body></html>"}

def route_after_human(state: AgentState):
    feedback = str(state.get("human_feedback", "") or "").lower()
    keywords = ["pdf", "search", "more info", "missing", "find"]
    if any(k in feedback for k in keywords):
        return "researcher"
    return "publish"

def human_approval_node(state: AgentState):
    # This node is the interrupt point
    pass

def publish_node(state: AgentState):
    topic = state["topic"]
    try:
        add_memory(topic, f"Newsletter published about: {topic}")
    except Exception as e:
        print(f"Failed to save to memory: {e}")
    return state

# Setup LangGraph graph
builder = StateGraph(AgentState)
builder.add_node("memory", memory_node)
builder.add_node("researcher", researcher_node)
builder.add_node("analyst", analyst_node)
builder.add_node("writer", writer_node)
builder.add_node("human_approval", human_approval_node)
builder.add_node("publish", publish_node)

builder.set_entry_point("memory")
builder.add_edge("memory", "researcher")
builder.add_edge("researcher", "analyst")
builder.add_edge("analyst", "writer")
builder.add_edge("writer", "human_approval")
builder.add_conditional_edges("human_approval", route_after_human, {"researcher": "researcher", "publish": "publish"})
builder.add_edge("publish", END)

memory = MemorySaver()
graph = builder.compile(checkpointer=memory, interrupt_before=["human_approval"])
