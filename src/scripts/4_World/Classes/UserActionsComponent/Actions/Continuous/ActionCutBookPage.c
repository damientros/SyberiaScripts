class ActionCutBookPageCB : ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousRepeat(2.5);
	}
};

class ActionCutBookPage extends ActionContinuousBase
{
	static const float BOOK_PAGE_HEALTH_COST = 0.10; // 10 pages per book

	void ActionCutBookPage()
	{
		m_CallbackClass = ActionCutBookPageCB;
		m_CommandUID      = DayZPlayerConstants.CMD_ACTIONFB_CRAFTING;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH;
		m_SpecialtyWeight = UASoftSkillsWeight.PRECISE_LOW;
	}
	
	override void CreateConditionComponents()  
	{	
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTNone;
	}

	override bool HasTarget()
	{
		return false;
	}

	override string GetText()
	{
		return "#syb_cutbookpage";
	}

	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{
		return item && item.IsInherited(ItemBook) && !item.IsRuined();
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		ItemBase book = action_data.m_MainItem;
		if (!book || !book.IsInherited(ItemBook))
			return;

		PlayerBase player = action_data.m_Player;
		if (player)
		{
			EntityAI page = player.GetInventory().CreateInInventory("Paper");
			if (!page)
			{
				vector dropPos = player.GetPosition() + (player.GetDirection() * 0.4);
				GetGame().CreateObjectEx("Paper", dropPos, ECE_PLACE_ON_SURFACE);
			}
		}

		float currentHealth01 = book.GetHealth01("", "");
		float newHealth01 = currentHealth01 - BOOK_PAGE_HEALTH_COST;
		if (newHealth01 <= 0)
		{
			book.Delete();
			return;
		}

		float maxHealth = book.GetMaxHealth("", "");
		book.SetHealth("", "", maxHealth * newHealth01);
	}
};
